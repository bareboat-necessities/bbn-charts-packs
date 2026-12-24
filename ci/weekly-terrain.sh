#!/bin/bash
# A dedicated main run already builds every regional pack absent from its
# ledger. Defer overlapping weekly work only for that exact terrain recipe.
set -euo pipefail
selection=$(cat)
if ! jq -e 'any(.[]; endswith("-3d") and .!="world-3d")' <<<"$selection" >/dev/null; then
    echo "$selection"
    exit 0
fi
api="$GITHUB_API_URL/repos/$GITHUB_REPOSITORY/actions"
get() {
    curl -fsS --retry 3 --max-time 45 -H "Authorization: Bearer $GH_TOKEN" "$api/$1"
}
# Read-only API failures must surface in planning, before launching duplicates.
runs=$(get 'workflows/terrain.yml/runs?branch=main&per_page=10')
head=$(jq -r '[.workflow_runs[] | select(.head_branch=="main" and
    .path==".github/workflows/terrain.yml" and (.status | IN("queued","in_progress","pending","waiting","requested")))] | first |
    if . then [.id,.head_sha,.created_at] | @tsv else empty end' <<<"$runs")
if [[ -n $head ]]; then
    read -r run sha started <<<"$head"
    [[ $run =~ ^[0-9]+$ && $sha =~ ^[a-f0-9]{40}$ ]]
    if [[ $(date -ud "$started" +%G-W%V) == "$(date -u +%G-W%V)" ]] &&
       git -c safe.directory="$PWD" merge-base --is-ancestor "$sha" HEAD &&
       git -c safe.directory="$PWD" diff --quiet "$sha" HEAD -- generator.sha regions/catalog.json LICENSES tools \
           ci/batches.cpp ci/chartplotter.sh ci/one-pack.sh .github/workflows/terrain.yml; then
        reviewed=$(git -c safe.directory="$PWD" show "$sha:reviews.json" | jq -ce --arg p "$(<generator.sha)" '.[$p].packs | keys')
        batches=$(native/bbn-pack jobs all | jq -c --argjson r "$reviewed" \
            'map(select(endswith("-3d") and .!="world-3d")) - $r' | native/pack-batches)
        jobs=$(get "runs/$run/jobs?per_page=100")
        active=$(jq -c '[.jobs[] | select((.status|IN("queued","in_progress","pending","waiting","requested")) or .conclusion=="success") |
            .name | select(startswith("regional / Validate pending ")) | ltrimstr("regional / Validate pending ")]' <<<"$jobs")
        owned=$(jq -c --argjson names "$active" '[.[] | select(.name as $n | $names | index($n)) | .packs[]]' <<<"$batches")
        deferred=$(jq -c --argjson ids "$owned" '. - (. - $ids)' <<<"$selection")
        echo "Terrain run $run already covers $deferred" >&2
        jq -c --argjson ids "$owned" '. - $ids' <<<"$selection"
        exit 0
    fi
fi
echo "$selection"
