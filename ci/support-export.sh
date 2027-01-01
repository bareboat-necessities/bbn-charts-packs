#!/bin/bash
# Copyright (c) 2026 Mikhail Grushinskiy
# The support exporter that pack builds run in CI. Regional terrain takes its
# inputs from the private relief cache when batch.sh restored them, and leaves
# new ones behind for the next build. The exporter still downloads whatever is
# missing, and the generator verifies every raster before it uses one.
set -euo pipefail
cache=${1:-} operation=${2:-} relief=${BBN_RELIEF:-}
# Only fixed editions. Other providers update their data under the same name.
editions=(copernicus-30-2021 copernicus-90-2021 gebco-2026 noaa-crm-2023-2025 provider-index)
count() { find "$1" -type f | wc -l; }
if [[ -n $relief && $operation == terrain-inputs ]]; then
    if [[ -d $relief/restored/relief-v1 && ! -e $cache/relief-v1 ]]; then
        count "$relief/restored/relief-v1" > "$relief/count"
        mv "$relief/restored/relief-v1" "$cache/relief-v1"
    fi
    types=${BBN_RELIEF_GRIDS:-}/world-relief-v1/gebco-2026-types.nc
    if [[ -f $types && ! -e $cache/world-relief-v1/gebco-2026-types.nc ]]; then
        ln "$types" "$cache/world-relief-v1/gebco-2026-types.nc"
    fi
elif [[ -n $relief && $operation == terrain && -d $cache/relief-v1 && ! -e $relief/new ]]; then
    # Composition starts after verification. Links keep the verified rasters
    # when the generator deletes its scratch directory, without a second copy.
    mkdir -p "$relief/new/relief-v1"
    for edition in "${editions[@]}"; do
        if [[ -d $cache/relief-v1/$edition ]]; then cp -al "$cache/relief-v1/$edition" "$relief/new/relief-v1/"; fi
    done
    if [[ $(count "$relief/new") == "$(cat "$relief/count" 2> /dev/null || echo 0)" ]]; then rm -r "$relief/new"; fi
fi
exec "$BBN_EXPORTER" "$@"
