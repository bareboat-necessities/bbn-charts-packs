#!/bin/bash
# The generator that pack builds run in CI. Its automatic preparation budget
# suits an onboard computer and admits about one OSEA chart at a time. A runner
# has memory to spare, so allow the largest budget the generator accepts. This
# limits how many charts are prepared at once and does not change their contents.
#
# Terrain builds also start from the world grid of the private relief cache when
# batch.sh restored and verified it. Otherwise the generator downloads its own.
# NOAA's charts come from the stored release in the same way. The generator then
# checks every one of them offline.
set -euo pipefail
cache='' previous=''
for argument in "$@"; do
    if [[ $previous == --cache-dir ]]; then cache=$argument; fi
    previous=$argument
done
grid=${BBN_RELIEF_GRIDS:-}/world-relief-v1/full.grid
charts=${BBN_NOAA_CHARTS:-}
for argument in "$@"; do
    if [[ $argument == --prepare-cached ]]; then
        set -- "$@" --prepare-memory-mib "${BBN_PREPARE_MIB:-1024}"
        break
    elif [[ $argument == --download-relief-world && -n $cache && -f $grid && ! -e $cache/world-relief-v1/full.grid ]]; then
        mkdir -p "$cache/world-relief-v1"
        ln "$grid" "$cache/world-relief-v1/full.grid"
        break
    elif [[ $argument == --download-noaa-usa && -n $cache && -n $charts ]]; then
        mkdir -p "$cache/noaa"
        cp -al "$charts/." "$cache/noaa/"
        set -- "$@" --offline
        break
    fi
done
exec "$BBN_GENERATOR" "$@"
