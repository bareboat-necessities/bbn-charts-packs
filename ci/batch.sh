#!/bin/bash
# Run one native build at a time. Isolate failures and reclaim volume space
# before starting the next pack. Pass the write token only to the publisher.
set -euo pipefail
token=${GH_TOKEN:-}
unset GH_TOKEN
mkdir -p reports
status=0
for id in "$@"; do
    [[ $id =~ ^[a-z0-9][a-z0-9-]*$ ]] || exit 2
    echo "::group::$id"
    scratch=$(mktemp -d "$PWD/.batch-XXXXXX")
    report="$PWD/reports/report-$id"
    mkdir "$report"
    started=$SECONDS
    result=failed
    if bash ci/one-pack.sh "$id" "$scratch"; then
        if [[ $PUBLISH == true ]]; then
            GH_TOKEN="$token" native/bbn-pack publish upload --folder "$scratch/dist" && result=passed
        else
            result=passed
        fi
    fi
    for file in "$scratch"/report/{*.manifest.json,*.time,enc-members.jsonl,metrics.json,coverage.json,prepared.json,installed.json,visual.json,unchanged,verified.txt}; do
        if [[ -f $file ]]; then mv "$file" "$report/"; fi
    done
    for file in "$report"/{*.time,metrics.json,coverage.json,visual.json}; do
        if [[ -f $file ]]; then echo "$file"; cat "$file"; echo; fi
    done
    rm -rf -- "$scratch"
    echo "::endgroup::"
    printf '%s — %s (%d s)\n\n' "$id" "$result" "$((SECONDS-started))" >> "$GITHUB_STEP_SUMMARY"
    if [[ $result != passed ]]; then
        echo "::error::Failed to build, verify or upload $id"
        status=1
    fi
done
exit "$status"
