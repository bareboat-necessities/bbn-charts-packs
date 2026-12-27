#!/bin/bash
# Reuse pull request results that were already verified with identical inputs.
#
# A receipt is the report of one pack that passed its complete native round
# trip. It stays valid while the local recipe (the key below), the pinned
# generator and the digest of every upstream catalogue are unchanged. Anything
# missing, unknown, older than a week or unreachable means a normal rebuild.
# Pull request and private weekly trial planning call "select". Publication never reads receipts.
set -euo pipefail

max_age=$((7*86400))

die() { echo "receipts: $*" >&2; exit 2; }

# Every committed file that can change a pack or how it is checked. The four
# excluded tools are the ones the generator leaves out of input_sha256 too.
recipe_files() {
    printf '%s\n' generator.sha CMakeLists.txt regions/catalog.json docs/CHS-NOTICE.txt \
        .github/workflows/build.yml ci/*.sh LICENSES/* tools/*.cpp tools/*.hpp |
        grep -vxE 'tools/(publish|benchmark|region_map|coverage_main)\.cpp' | LC_ALL=C sort
}

key() {
    local files
    mapfile -t files < <(recipe_files)
    (( ${#files[@]} > 20 )) || die "Run from the repository root"
    # The workflow sets this outside the repository. It decides whether chart
    # packs contain routing outlines, as in one-pack.sh.
    { sha256sum -- "${files[@]}"; echo "routing=$([[ ${BBN_ROUTING_INDEX:-false} == true ]] && echo true || echo false)"; } |
        sha256sum | cut -d' ' -f1
}

declare -A digests=()
# Sets $digest, which is no valid digest after a failed transfer. Each
# catalogue is fetched once, however many packs share it.
upstream_digest() {
    local url=$1 list=noaa-lists/${1##*/}
    if [[ -z ${digests[$url]:-} ]]; then
        digests[$url]=unavailable
        # A stored NOAA release takes the place of the live lists.
        if [[ $url == https://www.charts.noaa.gov/ENCs/* && -s noaa-lists/stored && -s $list ]]; then
            digests[$url]=$(sha256sum < "$list" | cut -d' ' -f1)
        elif curl --fail --silent --show-error --location --proto '=https' --proto-redir '=https' \
                --connect-timeout 30 --max-time 300 --retry 4 --retry-all-errors \
                --output "$work/upstream" -- "$url"; then
            digests[$url]=$(sha256sum < "$work/upstream" | cut -d' ' -f1)
        fi
    fi
    digest=${digests[$url]}
}

# Sets $reason and fails unless the receipt still describes a fresh build.
current() {
    local id=$1 dir=$2 manifest="$2/$1.manifest.json" url expected sources
    reason='no earlier result'
    [[ -s $manifest && -s $dir/verified.txt && $(< "$dir/verified.txt") == "$id" ]] || return 1
    reason='expired or incompatible result'
    jq -e --arg id "$id" --arg pin "$(< generator.sha)" --arg week "$(date -u +%G-W%V)" \
        --argjson now "$(date -u +%s)" --argjson age "$max_age" '
        (.generated_utc | fromdateiso8601) as $built |
        .id==$id and .generator==$pin and (.type | IN("vector","terrain","shapes")) and
        $built<=$now and $now-$built<$age and
        (.sources | length)>0 and (.sources.refresh_week // $week)==$week and
        all(.sources | to_entries[];
            (.key | IN("refresh_week","maximum_zoom","world_grid")) or
            (.value | type=="object" and (.url | type)=="string" and (.sha256 | type)=="string"))
        ' "$manifest" > /dev/null 2>&1 || return 1
    if [[ $(jq -r .type "$manifest") == vector ]]; then
        reason='incomplete result'
        [[ -s $dir/coverage.json && -s $dir/prepared.json && -s $dir/visual.json ]] || return 1
        cmp -s "$dir/prepared.json" "$dir/installed.json" || return 1
    fi
    # NOAA records its second catalogue as a digest beside the first URL.
    sources=$(jq -r '.sources[] | objects | [.url,.sha256],
        (if has("active_sha256") then [(.url | sub("[^/]*$";"ENCProdCat.xml")),.active_sha256] else empty end)
        | @tsv' "$manifest")
    while IFS=$'\t' read -r url expected; do
        [[ -n $url ]] || continue
        upstream_digest "$url"
        if [[ ! $expected =~ ^[0-9a-f]{64}$ || $digest != "$expected" ]]; then
            reason="changed ${url##*/}"
            return 1
        fi
    done <<< "$sources"
}

# stdin: selected pack IDs. stdout: the IDs that still need a build.
select_packs() {
    local store=$1 out=$2 id rebuild=()
    work=$(mktemp -d)
    trap 'rm -rf -- "$work"' EXIT
    mkdir -p "$out"
    local ids
    ids=$(jq -r '.[]')
    for id in $ids; do
        [[ $id =~ ^[a-z0-9][a-z0-9-]*$ ]] || die "Invalid pack ID"
        if current "$id" "$store/report-$id"; then
            cp -R -- "$store/report-$id" "$out/"
            echo "Reusing $id, built $(jq -r .generated_utc "$store/report-$id/$id.manifest.json")" >&2
        else
            echo "Building $id, $reason" >&2
            rebuild+=("$id")
        fi
    done
    printf '%s\n' "${rebuild[@]}" | jq -Rnc '[inputs | select(length>0)]'
}

# Keep the evidence the audit reads. Screenshots stay in the original artifact.
save() {
    local reports=$1 store=$2 dir id file
    mkdir -p "$store"
    for dir in "$reports"/report-*; do
        [[ -d $dir ]] || continue
        id=${dir##*/report-}
        [[ -s $dir/verified.txt && ! -e $dir/unchanged && ! -e $dir/held.txt ]] || continue
        # Virtual and harmonic packs take seconds and check live downloads.
        jq -e '.type | IN("vector","terrain","shapes")' "$dir/$id.manifest.json" > /dev/null || continue
        mkdir -p "$store/report-$id"
        for file in "$id.manifest.json" verified.txt {coverage,prepared,installed,visual,metrics}.json; do
            if [[ -f $dir/$file ]]; then cp -- "$dir/$file" "$store/report-$id/"; fi
        done
        echo "Saved $id"
    done
}

case "${1:-}:$#" in
    key:1) key ;;
    select:3) select_packs "$2" "$3" ;;
    save:3) save "$2" "$3" ;;
    *) die "Usage: receipts.sh key | select STORE OUT | save REPORTS STORE" ;;
esac
