#!/bin/bash
# Copyright (c) 2026 Mikhail Grushinskiy
# A reused result skips a real build. Anything short of an exact match with
# the current recipe and upstream catalogues has to be rejected.
set -euo pipefail
source=$1
receipts=$source/ci/receipts.sh
work=$(mktemp -d)
trap 'rm -rf -- "$work"' EXIT

# The key follows generation inputs. It ignores the publisher, the scheduler,
# review records and documentation, which cannot change a prepared pack.
mkdir -p "$work/repo/.github/workflows"
cp -R "$source"/{generator.sha,CMakeLists.txt,LICENSES,tools,ci,regions,reviews.json} "$work/repo/"
cp "$source/.github/workflows/build.yml" "$work/repo/.github/workflows/"
mkdir "$work/repo/docs"
cp "$source/docs/CHS-NOTICE.txt" "$work/repo/docs/"
cd "$work/repo"
original=$(bash ci/receipts.sh key)
[[ $original =~ ^[0-9a-f]{64}$ ]]
[[ $(cd "$source" && bash ci/receipts.sh key) == "$original" ]]
for file in tools/publish.cpp ci/batches.cpp reviews.json regions/README.md; do
    echo '// edit' >> "$file"
    [[ $(bash ci/receipts.sh key) == "$original" ]]
done
for file in generator.sha CMakeLists.txt regions/catalog.json tools/build.cpp tools/package.hpp \
        ci/one-pack.sh ci/batch.sh ci/receipts.sh LICENSES/NOAA-ENC.txt .github/workflows/build.yml; do
    cp "$file" "$work/saved"
    echo ' ' >> "$file"
    [[ $(bash ci/receipts.sh key) != "$original" ]]
    cp "$work/saved" "$file"
done
touch tools/new.cpp
[[ $(bash ci/receipts.sh key) != "$original" ]]
if (cd "$work" && bash "$receipts" key) 2> /dev/null; then exit 1; fi

# Serve upstream catalogues from files and count the transfers.
mkdir -p "$work/bin" "$work/web" "$work/select"
cat > "$work/bin/curl" <<'MOCK'
#!/bin/bash
set -eu
while (( $# )); do
    case $1 in --output) out=$2; shift ;; --) url=$2; shift ;; esac
    shift
done
echo "$url" >> "$WEB/requests"
cp "$WEB/${url##*/}" "$out"
MOCK
chmod +x "$work/bin/curl"
export PATH="$work/bin:$PATH" WEB="$work/web"
cd "$work/select"
printf '%040d\n' 7 > generator.sha
echo polygons > "$WEB/ENCProdCat_19115.xml"
echo active > "$WEB/ENCProdCat.xml"
echo osea > "$WEB/catalog.json"
echo shapes > "$WEB/OSMSHP_Catalog.xml"
digest() { sha256sum < "$WEB/$1" | cut -d' ' -f1; }

# make ID TYPE SOURCES [FILTER]
make() {
    local dir=reports/report-$1
    rm -rf "$dir"
    mkdir -p "$dir/screenshots/local"
    jq -n --arg id "$1" --arg type "$2" --argjson sources "$3" --arg pin "$(cat generator.sha)" \
        '{id:$id,type:$type,generator:$pin,sources:$sources,generated_utc:(now-3600|todateiso8601)} | '"${4:-.}" \
        > "$dir/$1.manifest.json"
    echo "$1" > "$dir/verified.txt"
    echo '{"chart":"revision"}' | tee "$dir/prepared.json" > "$dir/installed.json"
    echo '{}' | tee "$dir/coverage.json" > "$dir/visual.json"
    echo image > "$dir/screenshots/local/frame.png"
    if [[ $2 == vector ]]; then echo "wall=1.25 rss_kib=512" > "$dir/routing.time"; fi
}
noaa=$(jq -nc --arg a "$(digest ENCProdCat_19115.xml)" --arg b "$(digest ENCProdCat.xml)" \
    '{noaa:{url:"https://example.test/ENCs/ENCProdCat_19115.xml",sha256:$a,active_sha256:$b}}')
japan=$(jq -nc --arg a "$(digest catalog.json)" '{japan:{url:"https://example.test/japan/catalog.json",sha256:$a}}')
shapes=$(jq -nc --arg a "$(digest OSMSHP_Catalog.xml)" '{shapes:{url:"https://example.test/OSMSHP_Catalog.xml",sha256:$a}}')
week=$(jq -nc --arg w "$(date -u +%G-W%V)" '{refresh_week:$w,maximum_zoom:9,world_grid:"GEBCO_2026"}')
all='["noaa-east","noaa-west","osea-japan","world-3d","world-shapes","peru-raster","tides-currents"]'
reset() {
    rm -rf reports store reused
    make noaa-east vector "$noaa"
    make noaa-west vector "$noaa"
    make osea-japan vector "$japan"
    make world-3d terrain "$week"
    make world-shapes shapes "$shapes"
    make peru-raster virtual '{"catalogues":[]}'
    make tides-currents hydro "$week"
}
# Prints the packs that need a build after saving and selecting.
rebuilt() {
    rm -rf store reused
    bash "$receipts" save reports store > saved.txt
    echo "$all" | bash "$receipts" select store reused 2> log.txt
}
fresh='["peru-raster","tides-currents"]'

reset
: > "$WEB/requests"
[[ $(rebuilt) == "$fresh" ]]
[[ $(ls reused | wc -l) == 5 ]]
cmp reports/report-noaa-east/installed.json reused/report-noaa-east/installed.json
cmp reports/report-noaa-east/routing.time reused/report-noaa-east/routing.time
test -z "$(find store reused -name '*.png')"
# Both NOAA packs share one transfer of each catalogue.
[[ $(sort "$WEB/requests" | uniq -d | wc -l) == 0 && $(wc -l < "$WEB/requests") == 4 ]]
# A reused result can be saved again with its original date.
bash "$receipts" save reused again > /dev/null
diff -r store again
# No earlier results at all is an ordinary full build.
[[ $(echo "$all" | bash "$receipts" select missing reused 2> /dev/null) == "$all" ]]
[[ $(echo '[]' | bash "$receipts" select store reused) == '[]' ]]

# Each case may only send the affected pack back to a build.
expect_japan() { [[ $(rebuilt) == '["osea-japan","peru-raster","tides-currents"]' ]] || { cat log.txt; exit 1; }; }
reset; make osea-japan vector "$japan" '.generated_utc="2026-01-01T00:00:00Z"'; expect_japan
reset; make osea-japan vector "$japan" '.generated_utc=(now+86400|todateiso8601)'; expect_japan
reset; make osea-japan vector "$japan" '.generated_utc="unknown"'; expect_japan
reset; make osea-japan vector "$japan" '.generator="other"'; expect_japan
reset; make osea-japan vector "$japan" '.id="osea-other"'; expect_japan
reset; make osea-japan vector "$japan" '.sources={}'; expect_japan
reset; make osea-japan vector "$japan" '.sources.new_input="value"'; expect_japan
reset; make osea-japan vector "$japan" '.sources.new_input={sha256:"value"}'; expect_japan
reset; make osea-japan vector "$japan" '.sources.japan.url="https://example.test/unreachable"'; expect_japan
reset; make osea-japan vector "$japan" '.sources.japan.sha256="unavailable" | .sources.japan.url="https://example.test/unreachable"'; expect_japan
reset; rm reports/report-osea-japan/verified.txt; expect_japan
reset; echo other > reports/report-osea-japan/verified.txt; expect_japan
reset; echo old > reports/report-osea-japan/unchanged; expect_japan
reset; echo osea-japan > reports/report-osea-japan/held.txt; expect_japan
reset; rm reports/report-osea-japan/coverage.json; expect_japan
reset; rm reports/report-osea-japan/visual.json; expect_japan
reset; rm reports/report-osea-japan/routing.time; expect_japan
reset; echo '{"chart":"other"}' > reports/report-osea-japan/installed.json; expect_japan
reset; echo 'not json' > reports/report-osea-japan/osea-japan.manifest.json; expect_japan

# Changed upstream data returns every pack that reads it.
reset; echo newer > "$WEB/ENCProdCat.xml"
[[ $(rebuilt) == '["noaa-east","noaa-west","peru-raster","tides-currents"]' ]]
grep -Fxq 'Building noaa-east, changed ENCProdCat.xml' log.txt
echo active > "$WEB/ENCProdCat.xml"
reset; make world-3d terrain "$week" '.sources.refresh_week="2026-W01"'
[[ $(rebuilt) == '["world-3d","peru-raster","tides-currents"]' ]]

if echo '["../escape"]' | bash "$receipts" select store reused 2> /dev/null; then exit 1; fi
if echo 'invalid' | bash "$receipts" select store reused 2> /dev/null; then exit 1; fi
if bash "$receipts" unknown 2> /dev/null; then exit 1; fi

# The audit must include all vector packs, including reused ones. A subset
# cannot be compared against the full 18-region baseline.
reset
[[ $(rebuilt) == "$fresh" ]]
mkdir -p regions
jq -s '{packs:.}' reused/report-*/*.manifest.json > regions/catalog.json
for id in noaa-east noaa-west osea-japan; do
    file="reused/report-$id/$id.manifest.json"
    jq '. + {version:5,routing_schema:5,depth_reference_schema:5,
             components:{"routing.sqlite":4096,"depths.sqlite":8192},installed_size:32768}' "$file" > tmp
    mv tmp "$file"
done
bash "$source/ci/storage-report.sh" reused > storage.md
grep -Fq '| **Total** | 12288 | 24576 | 98304 | 3.75 |' storage.md
if grep -q 'baseline' storage.md; then exit 1; fi
rm reused/report-noaa-west/routing.time
if bash "$source/ci/storage-report.sh" reused > /dev/null 2>&1; then exit 1; fi
