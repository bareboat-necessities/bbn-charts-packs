#!/bin/bash
# Run one native build at a time. Isolate failures and reclaim volume space
# before starting the next pack. Pass the write token only to the publisher.
set -euo pipefail
token=${GH_TOKEN:-}
unset GH_TOKEN
mkdir -p reports
status=0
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
    timeout -k 30s "${left}s" bash ci/one-pack.sh "$id" "$scratch" 2>&1 |
        awk -v file="$report/progress.tsv" '
            /^Regional inputs [0-9]+\/[0-9]+ / {
                split($3, counts, "/")
                print systime() "\t" counts[1] "\t" counts[2] >> file
                close(file)
            }
            {print; fflush()}'
}
for id in "$@"; do
    [[ $id =~ ^[a-z0-9][a-z0-9-]*$ ]] || exit 2
    echo "::group::$id"
    scratch=$(mktemp -d "$PWD/.batch-XXXXXX")
    report="$PWD/reports/report-$id"
    mkdir "$report"
    started=$SECONDS
    result=failed
    oom_before=$(oom_count)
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
            if native/bbn-pack publish check --folder "$scratch/dist"; then
                GH_TOKEN="$token" native/bbn-pack publish upload --folder "$scratch/dist" && result=passed
            elif [[ $? == 3 && ( $GITHUB_EVENT_NAME == schedule || $GITHUB_EVENT_NAME == push ) ]]; then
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
    for file in "$scratch"/report/{*.manifest.json,*.time,metrics.json,coverage.json,prepared.json,installed.json,visual.json,unchanged,verified.txt,held.txt}; do
        if [[ -f $file ]]; then mv "$file" "$report/"; fi
    done
    for file in "$report"/{*.time,metrics.json,coverage.json,visual.json}; do
        if [[ -f $file ]]; then echo "$file"; cat "$file"; echo; fi
    done
    for phase in local installed; do
        for frame in "$scratch/report/screenshots/$phase/"*.png; do
            [[ -f $frame && ! -L $frame ]] || continue
            mkdir -p "$report/screenshots/$phase"
            mv "$frame" "$report/screenshots/$phase/"
        done
    done
    rm -rf -- "$scratch"
    echo "::endgroup::"
    printf '%s — %s (%d s)\n\n' "$id" "$result" "$((SECONDS-started))" >> "$GITHUB_STEP_SUMMARY"
    if [[ $result == failed ]]; then
        echo "::error::Failed to build, verify or upload $id"
        status=1
    fi
done
exit "$status"
