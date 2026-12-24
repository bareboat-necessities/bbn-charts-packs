#!/bin/bash
# Schedule private regional trials only. Never use these reports to publish.
set -euo pipefail
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
get() {
    curl -fsSL --retry 3 --max-time 90 -H "Authorization: Bearer $GH_TOKEN" \
        "$GITHUB_API_URL/repos/$GITHUB_REPOSITORY/actions/$1"
}
# Only read the named files. Check archive bytes against the Actions API.
archive() {
    local id hash
    read -r id hash <<<"$1"
    [[ $id =~ ^[0-9]+$ && $hash =~ ^sha256:[0-9a-f]{64}$ ]]
    get "artifacts/$id/zip" >"$work/report.zip"
    echo "${hash#sha256:}  $work/report.zip" | sha256sum --quiet -c -
}

# A deferred job can subsequently fail. Carry its ID to the next daily check
# until we see current evidence or give it its own trial. A carryover can only
# request work, never authorize a release or suppress a build.
regions=$(native/bbn-pack jobs all | jq -c 'map(select(endswith("-3d") and .!="world-3d"))')
selection=$(cat)
previous=$(get 'artifacts?name=weekly-terrain-deferred&per_page=100' |
    jq -r '[.artifacts[] | select(.name=="weekly-terrain-deferred" and .expired==false and .workflow_run.head_branch=="main" and
        .workflow_run.head_repository_id==.workflow_run.repository_id)] | max_by(.id) |
        if . then [.id,.digest]|@tsv else empty end')
if [[ -n $previous ]]; then
    archive "$previous"
    carry=$(unzip -p "$work/report.zip" deferred.json | jq -ce 'arrays')
    selection=$(jq -c --argjson extra "$carry" '.+$extra' <<<"$selection")
fi
wanted=$(jq -c --argjson ids "$selection" '. - (. - $ids)' <<<"$regions")
echo '[]' >deferred.json
if [[ $wanted == '[]' ]]; then echo '[]'; exit 0; fi

# Match only the latest main terrain run with the same pin, recipe and week.
# Reconstruct its groups from its own ledger, even if reviews have since moved.
runs=$(get 'workflows/terrain.yml/runs?branch=main&per_page=10')
head=$(jq -r '[.workflow_runs[] | select(.head_branch=="main" and
    .path==".github/workflows/terrain.yml")] | first |
    if . then [.id,.head_sha,.created_at,.status] | @tsv else empty end' <<<"$runs")
if [[ -z $head ]]; then echo "$wanted"; exit 0; fi
read -r run sha started status <<<"$head"
[[ $run =~ ^[0-9]+$ && $sha =~ ^[a-f0-9]{40}$ ]]
repo_git() { git -c safe.directory="$PWD" "$@"; }
if [[ $(date -ud "$started" +%G-W%V) != "$(date -u +%G-W%V)" ]] ||
   ! repo_git merge-base --is-ancestor "$sha" HEAD ||
   ! repo_git diff --quiet "$sha" HEAD -- generator.sha regions/catalog.json LICENSES tools \
       ci/batches.cpp ci/chartplotter.sh ci/support-export.sh ci/one-pack.sh .github/workflows/terrain.yml; then
    echo "$wanted"
    exit 0
fi
reviewed=$(repo_git show "$sha:reviews.json" | jq -ce --arg p "$(<generator.sha)" '(.[$p].packs // {}) | keys')
batches=$(jq -c --argjson r "$reviewed" '. - $r' <<<"$regions" | native/pack-batches)
jobs=$(get "runs/$run/jobs?per_page=100" | jq -c '[.jobs[] |
    select(.name | startswith("regional / Validate pending ")) |
    {key:(.name|ltrimstr("regional / Validate pending ")),value:(.conclusion // .status)}] | from_entries')
artifacts=$(get "runs/$run/artifacts?per_page=100")
mkdir "$work/reports"
while read -r name id; do
    state=$(jq -r --arg n "$name" '.[$n]' <<<"$jobs")
    case "$state" in
        queued|in_progress|pending|waiting|requested)
            if [[ $status != completed ]]; then echo "$id" >>"$work/deferred"; fi ;;
        success)
            # A job name alone says nothing about upstream catalogue changes.
            # Missing, unchanged-only or outdated reports require a normal trial.
            asset=$(jq -r --arg n "trials-report-$name" '.artifacts[] |
                select(.name==$n and .expired==false) | [.id,.digest]|@tsv' <<<"$artifacts")
            [[ -n $asset ]] || continue
            archive "$asset"
            dir="$work/reports/report-$id"
            mkdir "$dir"
            if unzip -p "$work/report.zip" "report-$id/$id.manifest.json" >"$dir/$id.manifest.json" &&
               unzip -p "$work/report.zip" "report-$id/verified.txt" >"$dir/verified.txt"; then
                jq -e '.type=="terrain" and .maximum_zoom==12 and .sources.refresh_week!=null' \
                    "$dir/$id.manifest.json" >/dev/null || rm -f "$dir/verified.txt"
            fi ;;
    esac
done < <(jq -r --argjson wanted "$wanted" '.[] | .name as $n | .packs[] |
    select(. as $id | $wanted | index($id)) | [$n,.] | @tsv' <<<"$batches")
if [[ -s $work/deferred ]]; then
    jq -Rsc 'split("\n")-[""]' "$work/deferred" >deferred.json
    echo "Recheck terrain run $run tomorrow for $(cat deferred.json)" >&2
fi
jq -c --slurpfile wait deferred.json '. - $wait[0]' <<<"$wanted" |
    env -u GH_TOKEN bash ci/receipts.sh select "$work/reports" "$work/current"
