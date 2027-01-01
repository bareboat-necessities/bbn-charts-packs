#!/bin/bash
# Copyright (c) 2026 Mikhail Grushinskiy
# Run up to BBN_PACK_LANES native builds at once, each in its own scratch
# directory. Isolate failures and reclaim volume space as each pack finishes.
# Pass the write token only to the publisher.
set -euo pipefail
token=${GH_TOKEN:-}
unset GH_TOKEN
# Regional terrain jobs on main may read and extend the private relief cache.
relief_token=${RELIEF_CACHE_TOKEN:-}
noaa_token=${NOAA_CACHE_TOKEN:-}
unset RELIEF_CACHE_TOKEN NOAA_CACHE_TOKEN
relief_format=$(cat relief.tree 2> /dev/null || :)
mkdir -p reports
lanes=${BBN_PACK_LANES:-1}
[[ $lanes =~ ^[1-8]$ ]] || exit 2
# Finish a running pack before starting another when disk space is short.
free_gib=${BBN_PACK_FREE_GIB:-25}
[[ $free_gib =~ ^[0-9]+$ ]] || exit 2
# Leave room inside the 350 minute job for setup, cleanup and artifact upload.
# One shared clock, including previous packs. Never interrupt a release upload.
budget=${BBN_BATCH_SECONDS:-19800}
[[ $budget =~ ^[1-9][0-9]*$ ]] || exit 2
deadline=$((SECONDS+budget))
# A killed child can surface as a generic nonzero generator exit. The
# cgroup counter is optional and covers the whole container, including
# siblings, so report its delta without assigning a cause to a process.
oom_count() {
    local file=${BBN_MEMORY_EVENTS:-/sys/fs/cgroup/memory.events}
    if [[ -f $file && -r $file ]]; then
        awk '/^oom_kill [0-9]+$/ { print $2; exit }' "$file" 2>/dev/null || :
    fi
}
generate() {
    local left=$((deadline-SECONDS))
    if (( left <= 0 )); then
        echo 'Batch generation deadline reached' > "$report/timeout.txt"
        return 124
    fi
    # Record counts only. Provider responses and raw diagnostic logs stay private.
    nice -n "$niceness" timeout -k 30s "${left}s" bash ci/one-pack.sh "$id" "$scratch" "$display" 2>&1 |
        awk -v file="$report/progress.tsv" '
            /^Regional inputs [0-9]+\/[0-9]+ / {
                split($3, counts, "/")
                print systime() "\t" counts[1] "\t" counts[2] >> file
                close(file)
            }
            {print; fflush()}'
}
# relief_cache SECONDS OPERATION NAME DIRECTORY
relief_cache() {
    local seconds=$1 limit=${BBN_RELIEF_SECONDS:-1800}
    shift
    if (( seconds > limit )); then seconds=$limit; fi
    if (( seconds <= 0 )); then echo "No time left for the private relief cache"; return 1; fi
    RELIEF_CACHE_TOKEN=$relief_token timeout -k 30s "${seconds}s" bash ci/relief-cache.sh "$@"
}
# A changed downloader in Chartplotter may cut its rasters differently, so its
# source revision is part of the name.
relief_name() { echo "$id-${relief_format:0:12}"; }
uses_relief() { [[ -n $relief_token && $id == *-3d && $id != world-3d && $relief_format =~ ^[0-9a-f]{40}$ ]]; }
# Packs of one batch share the worldwide grids. Anything missing is downloaded
# from its provider during the build.
restore_relief() {
    # A slow registry must leave time to download from the providers instead.
    local seconds=$(((deadline-SECONDS)/4)) unchecked="$PWD/.relief-grids.unchecked"
    export BBN_RELIEF="$scratch/relief" BBN_RELIEF_GRIDS="$PWD/.relief-grids"
    mkdir "$BBN_RELIEF"
    relief_cache "$seconds" restore "$(relief_name)" "$BBN_RELIEF/restored" &
    (
        flock 9
        if [[ -e $BBN_RELIEF_GRIDS ]]; then exit 0; fi
        # Chartplotter opens a grid that is already there without hashing it, so
        # no build may see this directory before the check.
        if relief_cache "$seconds" restore gebco-2026 "$unchecked"; then
            if (cd "$unchecked" && sha256sum --quiet -c "$OLDPWD/ci/gebco-2026.sha256"); then
                mv "$unchecked" "$BBN_RELIEF_GRIDS"
            else
                mkdir "$BBN_RELIEF_GRIDS"
            fi
        fi
        rm -rf -- "$unchecked"
    ) 9> "$logs/relief.lock" || :
    wait "$!" || :
}
# Packs of one run use the lists of one NOAA release. Only NOAA vector packs need its
# charts too. Without them, a build downloads lists and charts from NOAA.
restore_noaa() {
    if [[ ! -s noaa-lists/stored || $id != *-3d && $id != noaa-* ]]; then return 0; fi
    if [[ $id == noaa-* && $id != *-3d ]]; then
        export BBN_NOAA_CHARTS="$PWD/.noaa-charts"
        (
            flock 9
            if [[ -e $BBN_NOAA_CHARTS ]]; then exit 0; fi
            RELIEF_CACHE_TOKEN=$noaa_token timeout -k 30s 600s bash ci/noaa-files.sh charts noaa-lists "$BBN_NOAA_CHARTS"
        ) 9> "$logs/noaa.lock" || {
            unset BBN_NOAA_CHARTS
            if [[ $(< noaa-lists/stored) == trial ]]; then return 1; fi
            return 0
        }
    fi
    export BBN_NOAA_LISTS="$PWD/noaa-lists"
}
# Runs in a background subshell. A nonzero exit marks this pack as failed.
build_pack() {
    local id=$1 display=$2 niceness=$3
    echo "::group::$id"
    scratch=$(mktemp -d "$PWD/.batch-XXXXXX")
    report="$PWD/reports/report-$id"
    mkdir "$report"
    started=$SECONDS
    result=failed
    oom_before=$(oom_count)
    if uses_relief; then restore_relief; fi
    restore_noaa
    if [[ $PUBLISH == true && $GITHUB_EVENT_NAME == push && " ${STAGED_PACKS:-} " == *" $id "* ]]; then
        # The reviewed report is committed by the maintainer. Recheck its
        # exact manifest and remote volume digests; don't rebuild the relief.
        mkdir "$scratch/report"
        cp docs/results/staged/"$id"/{"$id".manifest.json,installed.json,verified.txt} "$scratch/report/"
        if GH_TOKEN="$token" native/bbn-pack publish verify-staged --folder "$scratch/report"; then
            result=passed
        else
            result=failed
        fi
    elif generate; then
        if [[ $PUBLISH == true && ! -s $scratch/report/unchanged ]]; then
            if [[ $GITHUB_EVENT_NAME == schedule ]]; then
                # Only verified reports from this run can authorize a new
                # edition. The catalogue job repeats all checks before release.
                GH_TOKEN="$token" native/bbn-pack publish weekly-stage --folder "$scratch" && result=passed
            elif native/bbn-pack publish check --folder "$scratch/dist"; then
                GH_TOKEN="$token" native/bbn-pack publish upload --folder "$scratch/dist" && result=passed
            elif [[ $? == 3 && $GITHUB_EVENT_NAME == push ]]; then
                printf '%s\n' "$id" > "$scratch/report/held.txt"
                echo "::warning::$id verified but awaiting release review"
                result=held
            fi
        elif [[ ${STAGE_TERRAIN:-false} == true && ! -s $scratch/report/unchanged ]]; then
            if GH_TOKEN="$token" native/bbn-pack publish stage-terrain --folder "$scratch"; then
                result=passed
            else
                result=failed
            fi
        else
            result=passed
        fi
    else
        code=$?
        stopped=$SECONDS
        oom_after=$(oom_count)
        kills=unknown
        if [[ -n $oom_before && -n $oom_after ]] && (( oom_after >= oom_before )); then
            kills=$((oom_after-oom_before))
        fi
        printf 'exit=%d elapsed_seconds=%d cgroup_oom_kills=%s\n' \
            "$code" "$((stopped-started))" "$kills" | tee "$report/failure.txt"
        # SIGKILL (137) alone does not imply the deadline was reached.
        if (( stopped >= deadline && (code == 124 || code == 137) )); then
            printf 'Generation stopped after %d seconds (exit %d)\n' "$((stopped-started))" "$code" > "$report/timeout.txt"
        fi
    fi
    for file in "$scratch"/report/{*.manifest.json,*.time,metrics.json,depths.json,coverage.json,prepared.json,installed.json,visual.json,unchanged,verified.txt,held.txt}; do
        if [[ -f $file ]]; then mv "$file" "$report/"; fi
    done
    for file in "$report"/{*.time,metrics.json,depths.json,coverage.json,visual.json}; do
        if [[ -f $file ]]; then echo "$file"; cat "$file"; echo; fi
    done
    for phase in local installed; do
        for frame in "$scratch/report/screenshots/$phase/"*.png; do
            [[ -f $frame && ! -L $frame ]] || continue
            mkdir -p "$report/screenshots/$phase"
            mv "$frame" "$report/screenshots/$phase/"
        done
    done
    # Verified rasters help the next attempt even if a later step failed. The
    # reports come first, and the job needs a few minutes to upload them.
    if [[ ${GITHUB_EVENT_NAME:-} != schedule && -d $scratch/relief/new ]]; then
        relief_cache "$((deadline-SECONDS+600))" save "$(relief_name)" "$scratch/relief/new" ||
            echo "::warning::Could not save the relief inputs of $id"
    fi
    rm -rf -- "$scratch"
    echo "::endgroup::"
    printf '%s — %s (%d s)\n\n' "$id" "$result" "$((SECONDS-started))" >> "$GITHUB_STEP_SUMMARY"
    if [[ $result == failed ]]; then
        echo "::error::Failed to build, verify or upload $id"
        exit 1
    fi
}
for id in "$@"; do [[ $id =~ ^[a-z0-9][a-z0-9-]*$ ]] || exit 2; done
logs=$(mktemp -d "$PWD/.batch-logs-XXXXXX")
trap 'rm -rf -- "$logs"' EXIT
declare -A running=()
status=0
# Packs sharing a runner would interleave. Print each log when its pack ends.
finish_one() {
    local pid='' code=0 id
    wait -n -p pid "${!running[@]}" || code=$?
    if [[ -z ${pid:-} ]]; then
        # Some Bash releases lose track here of a pack that ended before this
        # call. Waiting for it by number still returns its exit status.
        for pid in "${!running[@]}"; do
            if ! kill -0 "$pid" 2>/dev/null; then break; fi
        done
        code=0
        wait "$pid" || code=$?
    fi
    id=${running[$pid]}
    unset "running[$pid]"
    if [[ -f $logs/$id ]]; then
        cat "$logs/$id"
        rm -- "$logs/$id"
    fi
    if (( code )); then status=1; fi
}
has_room() {
    local free
    free=$(df --output=avail -B1 . | tail -n 1)
    (( ${free//[!0-9]/} >= free_gib << 30 ))
}
# xvfb-run probes for a free display without reserving it. Give every pack
# its own range so that simultaneous starts cannot choose the same number.
display=99
# The planner lists the longest packs first and those decide when the batch
# ends. Later packs get a lower CPU priority so that they don't delay them.
niceness=0
for id in "$@"; do
    while (( ${#running[@]} >= lanes )) || { (( ${#running[@]} )) && ! has_room; }; do finish_one; done
    display=$((display+10))
    if (( lanes == 1 )); then
        build_pack "$id" "$display" "$niceness" &
    else
        echo "Starting $id"
        build_pack "$id" "$display" "$niceness" > "$logs/$id" 2>&1 &
    fi
    running[$!]=$id
    if (( lanes > 1 && niceness < 9 )); then niceness=$((niceness+3)); fi
done
while (( ${#running[@]} )); do finish_one; done
exit "$status"
