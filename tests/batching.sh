#!/bin/bash
set -euo pipefail
generator=$1
planner=$2
scripts=$3
work=$(mktemp -d)
trap 'rm -rf -- "$work"' EXIT
cd "$work"
"$generator" jobs all | "$planner" > plan
[[ $(grep -o '"name":' plan | wc -l) == 18 ]]
[[ $(grep -o '"terrain-[0-9]*"' plan | wc -l) == 13 ]]
[[ $(echo '[]' | "$planner") == '[]' ]]
# All charts must have a slot ahead of long regional source acquisition.
[[ $(cat plan) == *'"charts-4"'*'"terrain-1"'* ]]
[[ $(cat plan) == *'"packs":["noaa-north-3d"]'* ]]
[[ $(echo '["new-3d","other-3d","future-3d"]' | "$planner") == '[{"name":"terrain-1","packs":["new-3d","future-3d"]},{"name":"terrain-2","packs":["other-3d"]}]' ]]
[[ $(echo '["new-3d","other-3d"]' | "$planner") == '[{"name":"terrain-1","packs":["new-3d","other-3d"]}]' ]]
[[ $(echo '["osea-japan-3d","noaa-gulf-3d"]' | "$planner") == *'"packs":["osea-japan-3d"]'*'"packs":["noaa-gulf-3d"]'* ]]
[[ $(cat plan) == *'"packs":["osea-australia-other-3d"]'* ]]
[[ $(cat plan) == *'"packs":["osea-europe-north-sea-3d","noaa-east-3d"]'* ]]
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
shift 3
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
test "$5" = "$(dirname "$PWD")/bin/chartplotter"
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
  osea-japan|osea-australia-west|osea-australia-east) echo '{}' > "dist/$3.manifest.json"; cp "dist/$3.manifest.json" report/ ;;
  *) exit 2 ;;
esac
EOF
chmod +x native/*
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

if BBN_MEMORY_EVENTS="$PWD/missing" BBN_BATCH_SECONDS=1 PUBLISH=false bash ci/batch.sh test-timeout test-expired; then exit 1; fi
grep -Eq '^exit=124 elapsed_seconds=[0-9]+ cgroup_oom_kills=unknown$' reports/report-test-timeout/failure.txt
test -s reports/report-test-timeout/timeout.txt
test -s reports/report-test-expired/timeout.txt
test ! -e reports/report-test-timeout/verified.txt
test ! -e reports/report-test-expired/verified.txt
grep -Eq $'^[0-9]+\t256\t777$' reports/report-test-timeout/progress.tsv
PUBLISH=false bash ci/batch.sh test-images
test -f reports/report-test-images/screenshots/local/frame.png
test -f reports/report-test-images/screenshots/installed/frame.png
test -z "$(find reports -name 'private.log' -o -type l)"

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
