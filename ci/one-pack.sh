#!/bin/bash
set -euo pipefail
id=$1
root=$PWD
cd "$2"
mkdir report dist
mode=()
if [[ $REBUILD != true && $GITHUB_EVENT_NAME != pull_request ]]; then mode=(--incremental); fi
if [[ ${BBN_ROUTING_INDEX:-false} == true ]]; then mode+=(--routing); fi
if [[ $id == tides-currents ]]; then
    "$root/native/harmonic-pack" "$root/bin/chartplotter"
else
    # The build looks for the support exporter beside the generator.
    mkdir bin
    ln -s "$root/ci/chartplotter.sh" bin/chartplotter
    ln -s "$root/ci/support-export.sh" bin/bbn-support-export
    BBN_GENERATOR="$root/bin/chartplotter" BBN_EXPORTER="$root/bin/bbn-support-export" xvfb-run -a -s "-screen 0 1280x800x24 -noreset" -n "${3:-99}" \
        "$root/native/bbn-pack" build --id "$id" --binary "$PWD/bin/chartplotter" "${mode[@]}"
fi
# User and system time of this shell, then of the build. Batch planning needs
# CPU use as well as wall time to decide how many packs can share a runner.
times > report/cpu.time
if [[ -s report/unchanged && ${mode[0]:-} == --incremental ]]; then exit 0; fi
test -s "report/$id.manifest.json"
cmp "report/$id.manifest.json" "dist/$id.manifest.json"
# The native round trip exercises acceptance. Test the two denial paths
# against this same manifest before a release can be staged.
if grep -Eq '"noaa":[[:space:]]*[{]' "report/$id.manifest.json"; then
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
    fi
fi
printf '%s\n' "$id" > report/verified.txt
