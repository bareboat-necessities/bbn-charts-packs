#!/bin/bash
set -euo pipefail
generator=$1
planner=$2
scripts=$3
work=$(mktemp -d)
trap 'rm -rf -- "$work"' EXIT
cd "$work"
"$generator" jobs all | "$planner" > plan
[[ $(grep -o '"name":' plan | wc -l) == 9 ]]
[[ $(grep -o '"terrain-[0-9]*"' plan | wc -l) == 6 ]]
[[ $(echo '[]' | "$planner") == '[]' ]]
# All charts must have a slot ahead of long regional source acquisition.
[[ $(cat plan) == *'"charts-3"'*'"terrain-1"'* ]]
# Charts run side by side, regional relief never does. The fixtures run once,
# away from the batch with the slowest pack.
[[ $(grep -o '"lanes":4,"name":"charts-[1-3]"' plan | wc -l) == 3 ]]
[[ $(grep -o '"lanes":1,"name":"terrain-[0-9]*"' plan | wc -l) == 6 ]]
[[ $(grep -o '"fixtures":true' plan | wc -l) == 1 ]]
[[ $(cat plan) == '[{"lanes":4,"name":"charts-1","packs":["world-3d",'* ]]
[[ $(cat plan) == *'"fixtures":true,"lanes":4,'* ]]
# The two longest regions have a runner each. Shorter ones share a runner only
# when they still end well before it.
[[ $(cat plan) == *'"packs":["noaa-north-3d"]'* ]]
[[ $(cat plan) == *'"packs":["osea-europe-southeast-3d"]'*'"packs":["osea-australia-other-3d","osea-europe-norway-north-3d"]'* ]]
[[ $(echo '["new-3d","other-3d"]' | "$planner") == '[{"fixtures":true,"lanes":1,"name":"terrain-1","packs":["new-3d"]},{"lanes":1,"name":"terrain-2","packs":["other-3d"]}]' ]]
[[ $(echo '["osea-europe-norway-3d","osea-japan-3d","osea-europe-straits-3d"]' | "$planner") == *'"packs":["osea-japan-3d"]'*'"packs":["osea-europe-straits-3d","osea-europe-norway-3d"]'* ]]
# Small selections stay on one runner.
[[ $(echo '["tides-currents","peru-raster","brazil-raster"]' | "$planner") == '[{"fixtures":true,"lanes":4,"name":"charts-1","packs":["brazil-raster","peru-raster","tides-currents"]}]' ]]
for selection in noaa vector virtual terrain region:japan osea-japan world-3d weekly; do
    "$generator" jobs "$selection" | "$planner" > subset
done
if echo '["noaa-east","noaa-east"]' | "$planner"; then exit 1; fi

# Failure must not prevent the next pack from being tried. No scratch data,
# provider files or write tokens should leak into another pack or report.
mkdir native
ln -s "$scripts" ci
export PATH="$work/native:$PATH" GITHUB_STEP_SUMMARY="$work/summary" REBUILD=false
export PUBLISH=true GH_TOKEN=test-token GITHUB_EVENT_NAME=workflow_dispatch
cat > native/xvfb-run <<'EOF'
#!/bin/bash
test "$4" = -n
echo "$5" >> "${DISPLAYS:-/dev/null}"
shift 5
exec "$@"
EOF
cat > native/bbn-pack <<'EOF'
#!/bin/bash
set -eu
if [[ $1 == publish ]]; then
    if [[ $2 == check ]]; then
        test -z "${GH_TOKEN:-}"
        if [[ -f "$4/osea-australia-west.manifest.json" ]]; then exit 3; fi
        if [[ -f "$4/osea-australia-east.manifest.json" ]]; then exit 1; fi
        exit 0
    fi
    test "$GH_TOKEN" = test-token
    test -f "$4/osea-japan.manifest.json"
    echo uploaded > uploaded
    exit 0
fi
test -z "${GH_TOKEN:-}"
test "$5" = "$PWD/bin/chartplotter"
test -L bin/bbn-support-export
echo "$3 $(nice)" >> "${PRIORITIES:-/dev/null}"
# Only the preparation command may change on its way to the generator.
[[ $("$5" --offline --prepare-cached --prepare-jobs 4) == "--offline --prepare-cached --prepare-jobs 4 --prepare-memory-mib 1024" ]]
[[ $("$5" --offline --verify-pack "$3") == "--offline --verify-pack $3" ]]
test "$6" = --incremental
touch report/private.log dist/volume
case $3 in
  test-timeout) echo "Regional inputs 256/777 private provider name" >&2; sleep 10 ;;
  test-early-kill) printf 'oom_kill 6\n' > "$BBN_MEMORY_EVENTS"; exit 137 ;;
  noaa-pacific) exit 1 ;;
  test-images)
    mkdir -p report/screenshots/{local,installed}
    touch report/screenshots/{installed,local}/{frame.png,private.log}
    ln -s "$PWD/report/private.log" report/screenshots/local/link.png
    echo '{}' > "dist/$3.manifest.json"; cp "dist/$3.manifest.json" report/ ;;
  noaa-east) echo old > report/unchanged ;;
  # Passes only while its two siblings are also running.
  test-lane-*)
    touch "$LANES/$3"
    for _ in {1..100}; do
        if [[ $(ls "$LANES" | wc -l) == 3 ]]; then break; fi
        sleep 0.1
    done
    test "$(ls "$LANES" | wc -l)" = 3
    echo "one $3"; sleep 0.2; echo "two $3"
    if [[ $3 == test-lane-b ]]; then exit 1; fi
    echo '{}' > "dist/$3.manifest.json"; cp "dist/$3.manifest.json" report/ ;;
  # Fails if any other pack is running at the same time.
  test-alone-*)
    mkdir "$LANES/alone"; sleep 0.2; rmdir "$LANES/alone"
    echo '{}' > "dist/$3.manifest.json"; cp "dist/$3.manifest.json" report/ ;;
  osea-japan|osea-australia-west|osea-australia-east) echo '{}' > "dist/$3.manifest.json"; cp "dist/$3.manifest.json" report/ ;;
  *) exit 2 ;;
esac
EOF
mkdir bin
printf '#!/bin/bash\necho "$*"\n' > bin/chartplotter
chmod +x native/* bin/chartplotter
if bash ci/batch.sh noaa-pacific osea-japan; then exit 1; fi
test -f uploaded
test ! -e reports/report-noaa-pacific/verified.txt
test "$(cat reports/report-osea-japan/verified.txt)" = osea-japan
PUBLISH=false bash ci/batch.sh noaa-east
test -s reports/report-noaa-east/unchanged
test ! -e reports/report-noaa-east/verified.txt
test -z "$(find . -name '.batch-*' -o -name private.log -o -name volume)"

# Automatic publication isolates review holds. Corrupt inputs and explicit
# requests for unapproved releases must still fail.
mkdir automatic
cd automatic
ln -s ../ci ci
ln -s ../native native
ln -s ../bin bin
GITHUB_EVENT_NAME=push bash ci/batch.sh osea-australia-west osea-japan
test -f uploaded
test -s reports/report-osea-australia-west/held.txt
test ! -e reports/report-osea-japan/held.txt
if GITHUB_EVENT_NAME=schedule bash ci/batch.sh osea-australia-east; then exit 1; fi
test ! -e reports/report-osea-australia-east/held.txt
mv reports first
if bash ci/batch.sh osea-australia-west; then exit 1; fi
test ! -e reports/report-osea-australia-west/held.txt

printf 'oom 8\noom_kill 5\n' > "$PWD/events"
if BBN_MEMORY_EVENTS="$PWD/events" PUBLISH=false bash ci/batch.sh test-early-kill; then exit 1; fi
grep -Eq '^exit=137 elapsed_seconds=[0-9]+ cgroup_oom_kills=1$' reports/report-test-early-kill/failure.txt
test ! -e reports/report-test-early-kill/timeout.txt
test ! -e reports/report-test-early-kill/verified.txt

# Bash SECONDS can tick between setting the batch deadline and launching
# the first process. Reserve two whole seconds for startup even at a tick
# boundary so the mock gets to emit progress before the real timeout.
if BBN_MEMORY_EVENTS="$PWD/missing" BBN_BATCH_SECONDS=3 PUBLISH=false bash ci/batch.sh test-timeout test-expired; then exit 1; fi
grep -Eq '^exit=124 elapsed_seconds=[0-9]+ cgroup_oom_kills=unknown$' reports/report-test-timeout/failure.txt
test -s reports/report-test-timeout/timeout.txt
test -s reports/report-test-expired/timeout.txt
test ! -e reports/report-test-timeout/verified.txt
test ! -e reports/report-test-expired/verified.txt
grep -Eq '^exit=124 elapsed_seconds=[0-9]+ cgroup_oom_kills=unknown$' reports/report-test-expired/failure.txt
grep -Eq $'^[0-9]+\t256\t777$' reports/report-test-timeout/progress.tsv
PUBLISH=false bash ci/batch.sh test-images
test -f reports/report-test-images/screenshots/local/frame.png
test -f reports/report-test-images/screenshots/installed/frame.png
test -z "$(find reports -name 'private.log' -o -type l)"

# Packs sharing a runner overlap, use separate displays and keep whole logs.
# One failure neither stops nor hides the others.
export LANES="$work/lanes" DISPLAYS="$work/displays" PRIORITIES="$work/priorities"
mkdir "$LANES"
if BBN_PACK_LANES=3 BBN_PACK_FREE_GIB=0 PUBLISH=false bash ci/batch.sh test-lane-a test-lane-b test-lane-c > lanes.log; then exit 1; fi
test "$(cat reports/report-test-lane-a/verified.txt)" = test-lane-a
test ! -e reports/report-test-lane-b/verified.txt
test -s reports/report-test-lane-b/failure.txt
test "$(cat reports/report-test-lane-c/verified.txt)" = test-lane-c
test -s reports/report-test-lane-a/cpu.time
[[ $(sort -u "$DISPLAYS" | wc -l) == 3 ]]
# Earlier packs are longer and keep their priority over later ones.
base=$(nice)
[[ $(sort "$PRIORITIES") == "test-lane-a $base"$'\n'"test-lane-b $((base+3))"$'\n'"test-lane-c $((base+6))" ]]
for id in a b c; do
    [[ $(grep -A1 "^one test-lane-$id\$" lanes.log | tail -n 1) == "two test-lane-$id" ]]
done
grep -Fq '::error::Failed to build, verify or upload test-lane-b' lanes.log
[[ $(grep -c '^::error::' lanes.log) == 1 ]]
rm -r "${LANES:?}"/*
# Neither one lane nor a nearly full disk may overlap two packs.
BBN_PACK_LANES=1 PUBLISH=false bash ci/batch.sh test-alone-a test-alone-b
BBN_PACK_LANES=3 BBN_PACK_FREE_GIB=999999 PUBLISH=false bash ci/batch.sh test-alone-c test-alone-d test-alone-e
for id in a b c d e; do test -s "reports/report-test-alone-$id/verified.txt"; done
# Statuses survive a shell whose "wait -n" forgets packs that already ended.
cat > forgetful <<'EOF'
wait() { if [[ $1 == -n ]]; then pid=''; return 127; fi; builtin wait "$@"; }
EOF
rm -r reports
if BASH_ENV="$PWD/forgetful" BBN_PACK_LANES=3 BBN_PACK_FREE_GIB=0 PUBLISH=false bash ci/batch.sh test-lane-a test-lane-b test-lane-c > lanes.log; then exit 1; fi
test -s reports/report-test-lane-a/verified.txt
test -s reports/report-test-lane-b/failure.txt
test -s reports/report-test-lane-c/verified.txt
[[ $(grep -c '^two ' lanes.log) == 3 && $(grep -c '^::error::' lanes.log) == 1 ]]
if BBN_PACK_LANES=0 PUBLISH=false bash ci/batch.sh test-alone-f; then exit 1; fi
test -z "$(find . -maxdepth 1 -name '.batch-*')"

# Staged regional relief never goes through the expensive generator twice.
mkdir -p docs/results/staged/noaa-east-3d
cd docs/results/staged/noaa-east-3d
printf '{}' > noaa-east-3d.manifest.json
printf '{}' > installed.json
printf 'noaa-east-3d\n' > verified.txt
cd ../../../..
# Use a separate fake native command to prove no generation or upload occurs.
mkdir resume
cd resume
ln -s ../ci ci
ln -s ../docs docs
mkdir native
cat > native/bbn-pack <<'MOCK'
#!/bin/bash
set -eu
test "$1" = publish && test "$2" = verify-staged
test "$GH_TOKEN" = test-token
test -s "$4/noaa-east-3d.manifest.json"
test -s "$4/installed.json"
test "$(cat "$4/verified.txt")" = noaa-east-3d
MOCK
chmod +x native/bbn-pack
STAGED_PACKS=noaa-east-3d GITHUB_EVENT_NAME=push bash ci/batch.sh noaa-east-3d
test -s reports/report-noaa-east-3d/verified.txt

# Regional terrain starts from the private relief cache and extends it with
# fixed editions only. The generator sees no token, and a cache that is empty or
# broken never fails a pack.
mkdir -p "$work/relief"/{ci,bin,native,store/gebco-2026/world-relief-v1}
cd "$work/relief"
for file in "$scripts"/*.sh; do ln -s "$file" ci/; done
rm ci/relief-cache.sh
export STORE="$PWD/store"
cat > ci/relief-cache.sh <<'MOCK'
set -eu
test "$RELIEF_CACHE_TOKEN" = relief-token
test -z "${GH_TOKEN:-}"
echo "$1 $2" >> "$STORE/log"
case $1 in
    restore)
        # Grids stay out of sight of the build until their digests match.
        if [[ $2 == gebco-2026 ]]; then test "${3##*/}" = .relief-grids.unchecked; fi
        if [[ -e $STORE/interrupted ]]; then mkdir "$3"; echo partial > "$3/part"; exit 1; fi
        test -d "$STORE/$2"; cp -R "$STORE/$2" "$3" ;;
    save)
        # The reports are safe before an upload that may run out of time.
        test -s "reports/report-${2%-*}/verified.txt"
        test -s "reports/report-${2%-*}/${2%-*}.manifest.json"
        test ! -e "$STORE/broken"; rm -rf "${STORE:?}/$2"; cp -R "$3" "$STORE/$2" ;;
esac
MOCK
cat > native/bbn-pack <<'MOCK'
#!/bin/bash
set -eu
test -z "${RELIEF_CACHE_TOKEN:-}"
mkdir cache
"$5" --cache-dir "$PWD/cache" --download-relief-world --relief-resolution full
bin/bbn-support-export "$PWD/cache" terrain-inputs windows
bin/bbn-support-export "$PWD/cache" terrain runs
rm -r cache
echo '{"sources":{"noaa": {"url":"x"}}}' > "dist/$3.manifest.json"
cp "dist/$3.manifest.json" report/
MOCK
cat > bin/chartplotter <<'MOCK'
#!/bin/bash
if [[ $1 == --cache-dir ]]; then
    test "$*" = "--cache-dir $2 --download-relief-world --relief-resolution full"
    for level in coarse medium full; do
        cat "$2/world-relief-v1/$level.grid" >> "$STORE/log" 2> /dev/null || echo "download $level" >> "$STORE/log"
    done
fi
MOCK
cat > bin/bbn-support-export <<'MOCK'
#!/bin/bash
set -eu
if [[ $2 == terrain ]]; then echo composed >> "$STORE/log"; exit 0; fi
if [[ -s $1/world-relief-v1/gebco-2026-types.nc ]]; then echo types >> "$STORE/log"; fi
for crop in copernicus-30-2021/1.tif gebco-2026/1.nc usgs/1.tif ${EXTRA:-}; do
    if [[ ! -e $1/relief-v1/$crop ]]; then
        echo "download $crop" >> "$STORE/log"
        mkdir -p "$1/relief-v1/$(dirname "$crop")"
        echo "$crop" > "$1/relief-v1/$crop"
    fi
done
MOCK
# The consent test runs for every pack that names NOAA charts as a source.
rm ci/noaa-consent.sh
echo 'echo consent >> "$STORE/log"' > ci/noaa-consent.sh
chmod +x native/* bin/*
echo world > store/gebco-2026/world-relief-v1/full.grid
echo types > store/gebco-2026/world-relief-v1/gebco-2026-types.nc
(cd store/gebco-2026 && sha256sum world-relief-v1/*) > ci/gebco-2026.sha256
printf '%040d\n' 5 > relief.tree
relief() {
    rm -rf reports store/log
    RELIEF_CACHE_TOKEN=relief-token PATH="$PWD/native:$PATH" PUBLISH=false bash ci/batch.sh "$@"
    for id in "$@"; do test -s "reports/report-$id/verified.txt"; done
    test -z "$(find . -name '.batch-*')"
}
logged() { LC_ALL=C sort store/log | tr '\n' ','; }
# Without the overviews that ship with Chartplotter, it downloads them.
relief bare-3d
[[ $(logged) == *'download coarse,'*'download medium,'*'world,' ]]
rm -r .relief-grids store/bare-3d-000000000000
mkdir -p share/bbn-chartplotter
echo coarse > share/bbn-chartplotter/gebco-2026-coarse.nc
echo medium > share/bbn-chartplotter/gebco-2026-medium.nc
relief new-3d
[[ $(logged) == 'coarse,composed,consent,download copernicus-30-2021/1.tif,download gebco-2026/1.nc,download usgs/1.tif,medium,restore gebco-2026,restore new-3d-000000000000,save new-3d-000000000000,types,world,' ]]
test ! -e store/new-3d-000000000000/relief-v1/usgs
rm -r .relief-grids
relief new-3d
[[ $(logged) == 'coarse,composed,consent,download usgs/1.tif,medium,restore gebco-2026,restore new-3d-000000000000,types,world,' ]]
rm -r .relief-grids
# One copy of the grids serves the whole batch. New rasters are added.
EXTRA=copernicus-90-2021/7.tif relief new-3d other-3d
[[ $(grep -c 'restore gebco-2026' store/log) == 1 && $(grep -c '^save ' store/log) == 2 ]]
[[ $(find store/new-3d-000000000000 -type f | wc -l) == 3 ]]
# A grid other than the pinned edition is dropped.
rm -r .relief-grids
echo other > store/gebco-2026/world-relief-v1/full.grid
relief new-3d other-3d
[[ $(grep -c 'restore gebco-2026' store/log) == 1 ]]
if grep -Eq '^(other|types)$' store/log; then exit 1; fi
# An interrupted restore leaves nothing behind.
rm -r .relief-grids
touch store/interrupted
relief new-3d
test ! -e .relief-grids
test ! -e .relief-grids.unchecked
if grep -Eq '^(other|types|world)$' store/log; then exit 1; fi
rm store/interrupted
touch store/broken
rm -r store/gebco-2026
relief third-3d
grep -Fq 'save third-3d' store/log
relief world-3d
[[ $(logged) == coarse,composed,*'download full,'*medium,* && $(logged) != *restore* ]]
rm relief.tree
relief new-3d
[[ $(logged) != *restore* && $(logged) != *save* ]]

# Every pack of a run uses the stored NOAA release. Chart packs also get their
# own links to its charts, or else download both lists and charts from NOAA.
mkdir -p "$work/noaa"/{ci,bin,native,noaa-lists,store}
cd "$work/noaa"
for file in "$scripts"/*.sh; do ln -s "$file" ci/; done
rm ci/noaa-files.sh ci/noaa-consent.sh
export STORE="$PWD/store"
echo ':' > ci/noaa-consent.sh
cat > ci/noaa-files.sh <<'MOCK'
set -eu
test "$RELIEF_CACHE_TOKEN" = noaa-token
test "$1 $2" = 'charts noaa-lists'
echo charts >> "$STORE/log"
test ! -e "$STORE/broken"
mkdir "$3"
echo index > "$3/catalog-v1.txt"
echo cell > "$3/US1AAAAA.zip"
MOCK
cat > native/bbn-pack <<'MOCK'
#!/bin/bash
set -eu
test -z "${NOAA_CACHE_TOKEN:-}${RELIEF_CACHE_TOKEN:-}"
mkdir cache
if [[ ${BBN_NOAA_LISTS:-} ]]; then test -s "$BBN_NOAA_LISTS/stored"; echo "$3 lists" >> "$STORE/log"; fi
if [[ $3 != *-3d || $3 == noaa-* ]]; then "$5" --cache-dir "$PWD/cache" --download-noaa-usa; fi
# Packs drop the charts they do not need.
rm -r cache
echo '{"sources":{}}' > "dist/$3.manifest.json"
cp "dist/$3.manifest.json" report/
MOCK
cat > bin/chartplotter <<'MOCK'
#!/bin/bash
set -eu
if [[ -s $2/noaa/US1AAAAA.zip && -s $2/noaa/catalog-v1.txt ]]; then
    test "${*:3}" = '--download-noaa-usa --offline'
    echo linked >> "$STORE/log"
else
    test "${*:3}" = --download-noaa-usa
    echo downloaded >> "$STORE/log"
fi
MOCK
chmod +x native/* bin/*
noaa() {
    rm -rf reports store/log .noaa-charts
    NOAA_CACHE_TOKEN=noaa-token PATH="$PWD/native:$PATH" PUBLISH=false bash ci/batch.sh "$@"
    for id in "$@"; do test -s "reports/report-$id/verified.txt"; done
}
noaa noaa-east
[[ $(logged) == 'downloaded,' ]]
echo now > noaa-lists/stored
noaa noaa-lakes-rivers-3d
[[ $(logged) == "charts,linked,noaa-lakes-rivers-3d lists," ]]
noaa noaa-east noaa-west new-3d
[[ $(logged) == 'charts,linked,linked,new-3d lists,noaa-east lists,noaa-west lists,' ]]
[[ -s .noaa-charts/US1AAAAA.zip ]]
noaa osea-japan
[[ $(logged) == 'downloaded,' ]]
touch store/broken
noaa noaa-east new-3d
[[ $(logged) == 'charts,downloaded,new-3d lists,' ]]

# The Thursday planner must not duplicate in-flight regional terrain, even
# when the generator had no reviews entry at the start of the dedicated run.
mkdir "$work/weekly"
cd "$work/weekly"
ln -s "$scripts" ci
mkdir native
ln -s "$planner" native/pack-batches
export PATH="$PWD/native:$PATH" GITHUB_API_URL=https://example.org GITHUB_REPOSITORY=test/repo
echo pin >generator.sha
echo '{}' >reviews.json
git init -q
git add generator.sha reviews.json
git -c user.name=test -c user.email=test@example.org commit -qm base
export SHA DIGEST
SHA=$(git rev-parse HEAD)
DIGEST=$(printf abc | sha256sum | cut -d' ' -f1)
cat >native/bbn-pack <<'MOCK'
#!/bin/bash
test "$*" = "jobs all" || exit 1
echo '["world-3d","new-3d","other-3d","future-3d","new"]'
MOCK
cat >native/curl <<'MOCK'
#!/bin/bash
set -eu
case ${!#} in
    */artifacts\?name=*)
        if [[ ${CARRY:-} ]]; then
            jq -nc --arg hash "sha256:$DIGEST" '{artifacts:[{name:"weekly-terrain-deferred",
                id:22,expired:false,digest:$hash,workflow_run:{head_branch:"main",head_repository_id:1,repository_id:1}}]}'
        else echo '{"artifacts":[]}'; fi ;;
    */terrain.yml/runs*)
        jq -nc --arg sha "$SHA" '{workflow_runs:[{head_branch:"main",path:".github/workflows/terrain.yml",
            id:456,head_sha:$sha,status:"queued",created_at:(now|todateiso8601)}]}' ;;
    */456/jobs*)
        jq -nc --arg state "${STATE:-queued}" '{jobs:[
            {name:"regional / Validate pending terrain-1",status:$state},
            {name:"regional / Validate pending terrain-2",status:"completed",conclusion:"failure"}]}' ;;
    */456/artifacts*)
        jq -nc --arg hash "sha256:$DIGEST" '{artifacts:[{name:"trials-report-terrain-1",expired:false,id:11,digest:$hash}]}' ;;
    */zip) printf %s "${ZIP:-abc}" ;;
    https://example.org/source)
        test -z "${GH_TOKEN:-}"
        printf %s "${DATA:-abc}" >"${@: -3:1}" ;;
    *) exit 1 ;;
esac
MOCK
cat >native/unzip <<'MOCK'
#!/bin/bash
case ${!#} in
    deferred.json) echo '["new-3d","world-3d","bogus"]' ;;
    report-new-3d/verified.txt) echo new-3d ;;
    report-new-3d/new-3d.manifest.json)
        jq -nc --arg week "$(date -u +%G-W%V)" --arg hash "$DIGEST" '{
            id:"new-3d",generator:"pin",type:"terrain",maximum_zoom:12,generated_utc:(now|todateiso8601),
            sources:{refresh_week:$week,shapes:{url:"https://example.org/source",sha256:$hash}}}' ;;
    *) exit 1 ;;
esac
MOCK
chmod +x native/{bbn-pack,curl,unzip}
weekly() { GH_TOKEN=test bash ci/weekly-terrain.sh; }
[[ $(weekly <<<'["world-3d","new-3d","other-3d","new"]') == '["other-3d"]' ]]
[[ $(cat deferred.json) == '["new-3d"]' ]]
[[ $(CARRY=1 STATE=failure weekly <<<'[]') == '["new-3d"]' ]]
[[ $(CARRY=1 STATE=success weekly <<<'[]') == '[]' ]]
[[ $(STATE=success weekly <<<'["new-3d","future-3d"]') == '["future-3d"]' ]]
[[ $(STATE=success DATA=changed weekly <<<'["new-3d"]') == '["new-3d"]' ]]
if STATE=success ZIP=corrupt weekly <<<'["new-3d"]'; then exit 1; fi
echo different >generator.sha
git add generator.sha
git -c user.name=test -c user.email=test@example.org commit -qm repin
[[ $(weekly <<<'["new-3d"]') == '["new-3d"]' ]]
