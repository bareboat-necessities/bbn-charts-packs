#!/bin/bash
# Copyright (c) 2026 Mikhail Grushinskiy
# The generator that pack builds run in CI. Its automatic preparation budget
# suits an onboard computer and admits about one OSEA chart at a time. A runner
# has memory to spare, so allow the largest budget the generator accepts. This
# limits how many charts are prepared at once and does not change their contents.
#
# The two world overviews ship with Chartplotter. Without them, every terrain
# build requests the same small files from GEBCO's server and fails when that
# stalls. Terrain builds also start from the full world grid of the private relief
# cache when batch.sh restored and verified it. Otherwise the generator downloads
# its own.
# NOAA's charts come from the stored release in the same way. The generator then
# checks every one of them offline.
set -euo pipefail
cache='' previous=''
for argument in "$@"; do
    if [[ $previous == --cache-dir ]]; then cache=$argument; fi
    previous=$argument
done
share=${BBN_GENERATOR%/*}/../share/bbn-chartplotter
place() { if [[ -f $1 && ! -e $cache/world-relief-v1/$2.grid ]]; then ln "$1" "$cache/world-relief-v1/$2.grid"; fi; }
charts=${BBN_NOAA_CHARTS:-}
for argument in "$@"; do
    if [[ $argument == --prepare-cached ]]; then
        set -- "$@" --prepare-memory-mib "${BBN_PREPARE_MIB:-1024}"
        break
    elif [[ $argument == --download-relief-world && -n $cache ]]; then
        mkdir -p "$cache/world-relief-v1"
        place "$share/gebco-2026-coarse.nc" coarse
        place "$share/gebco-2026-medium.nc" medium
        place "${BBN_RELIEF_GRIDS:-}/world-relief-v1/full.grid" full
        break
    elif [[ $argument == --download-noaa-usa && -n $cache && -n $charts ]]; then
        mkdir -p "$cache/noaa"
        cp -al "$charts/." "$cache/noaa/"
        set -- "$@" --offline
        break
    fi
done
exec "$BBN_GENERATOR" "$@"
