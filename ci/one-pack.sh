#!/bin/bash
set -euo pipefail
id=$1
root=$PWD
cd "$2"
mkdir report dist
mode=()
if [[ $REBUILD != true && $GITHUB_EVENT_NAME != pull_request ]]; then mode=(--incremental); fi
xvfb-run -a -s "-screen 0 1280x800x24 -noreset" "$root/native/bbn-pack" build --id "$id" --binary "$root/bin/chartplotter" "${mode[@]}"
if [[ -s report/unchanged && ${#mode[@]} == 1 ]]; then exit 0; fi
test -s "report/$id.manifest.json"
cmp "report/$id.manifest.json" "dist/$id.manifest.json"
# The native round trip exercises acceptance. Test the two denial paths
# against this same manifest before a release can be staged.
if [[ -s report/noaa.time ]]; then
    bash "$root/ci/noaa-consent.sh" "$root/bin/chartplotter" "$root/LICENSES/NOAA-ENC.txt" "$PWD/dist/$id.manifest.json"
fi
if [[ $GITHUB_EVENT_NAME == pull_request ]]; then
    if [[ $id == *-raster ]]; then
        /usr/bin/time -f 'wall=%e rss_kib=%M reads=%I writes=%O' -o report/install.time \
            "$root/bin/chartplotter" --packs-dir "$PWD/raster" --install-pack "$PWD/dist/$id.manifest.json"
        mv raster "relocated-海"
        "$root/bin/chartplotter" --packs-dir "$PWD/relocated-海" --offline --verify-pack "$id"
        du -sb "relocated-海" | tee report/raster.time
        "$root/bin/chartplotter" --packs-dir "$PWD/relocated-海" --offline --remove-pack "$id"
    elif [[ $id == world-shapes ]]; then
        "$root/native/hydro_e2e" "$root/bin/chartplotter" "$root/bin/bbn-support-export" > report/hydro.time
    fi
fi
printf '%s\n' "$id" > report/verified.txt
