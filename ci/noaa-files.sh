#!/bin/bash
# Copyright (c) 2026 Mikhail Grushinskiy
# Keep one verified release of NOAA's lists and charts in a private registry.
#
#   noaa-files.sh lists LISTS            Restore the two lists of that release.
#   noaa-files.sh charts LISTS CHARTS    Restore the charts that belong to them.
#   noaa-files.sh refresh LISTS          Download, verify and store a release.
#   noaa-files.sh checksum LISTS         Print one digest for the lists.
#
# NOAA's servers can return copies up to a day old, each file from another day.
# Charts and lists of a stored release always agree. All published packs have to
# name the same NOAA release, so builds and reviews on different days need one
# that stays. Without it, builds download from NOAA themselves.
set -euo pipefail
operation=${1:-} lists=${2:-} charts=${3:-}
[[ -n $lists ]] || exit 2
export BBN_CACHE_PACKAGE=bbn-noaa-sources
cache_token=${RELIEF_CACHE_TOKEN:-}
unset RELIEF_CACHE_TOKEN
store() { RELIEF_CACHE_TOKEN=$cache_token bash "$(dirname "$0")/relief-cache.sh" "$@"; }
# The generator writes the index beside the charts, so its revision counts too.
release_id() { cat "$lists/ENCProdCat_19115.xml" "$lists/ENCProdCat.xml" generator.sha | sha256sum | cut -c1-12; }
checksum() { (cd "$lists" && sha256sum ENCProdCat.xml ENCProdCat_19115.xml stored) | sha256sum | cut -d' ' -f1; }

restore_lists() {
    store restore noaa-lists "$lists" || return 1
    local stored='' pin=''
    read -r stored pin < "$lists/stored" || :
    # Scheduled runs replace it twice a week. Don't build from a forgotten one.
    if [[ $stored =~ ^[0-9]{10}$ ]] && (( $(date +%s)-stored < 8*86400 )) && [[ $pin == "$(< generator.sha)" ]] &&
       [[ -s $lists/ENCProdCat_19115.xml && -s $lists/ENCProdCat.xml ]]; then
        echo "NOAA release $(release_id), stored $(date -u -d "@$stored" +%F)"
        return 0
    fi
    echo "The stored NOAA release is incomplete, too old or from another generator"
    rm -rf -- "$lists"
    return 1
}

restore_charts() {
    [[ -n $charts ]] || exit 2
    if [[ $(< "$lists/stored") == trial ]]; then
        # No registry write or chart upload from a pull request.
        work=$(mktemp -d "$PWD/.noaa-XXXXXX")
        trap 'rm -rf -- "$work"' EXIT
        download_release || return 1
        find "$work/cache/noaa" -type f \( -name '*.lock' -o -name '*.incoming*' \) -delete
        mv "$work/cache/noaa" "$charts"
        return
    fi
    store restore "noaa-charts-$(release_id)" "$charts" && [[ -s $charts/catalog-v1.txt ]]
}

# Compare the edition and the latest update of each active chart with the lists.
same_release() {
    local archive=$1
    native/bbn-pack noaa-verify "$lists" "$lists/ENCProdCat_19115.xml" > "$work/listed"
    unzip -p "$archive" 'ENC_ROOT/*/*.000' |
        LC_ALL=C grep -aoP '(US[A-Z0-9]{6})\.000\x1f[0-9]+\x1f[0-9]+(?=\x1f)' | tr '\037' ' ' |
        sed 's/\.000 / /' > "$work/bases"
    unzip -Z1 "$archive" 'ENC_ROOT/*/*.[0-9][0-9][0-9]' | sed 's#.*/##; s/\./ /' > "$work/updates"
    awk 'FILENAME==ARGV[1] { if (!($1 in edition)) { edition[$1]=$2; update[$1]=$3+0 } next }
        FILENAME==ARGV[2] { if ($2+0>update[$1]) update[$1]=$2+0; next }
        { total++; if (!($1 in edition) || edition[$1] "." update[$1]!=$2) different++ }
        END { printf "%d of %d charts differ from the lists\n",different,total; exit !total || different>0 }' \
        "$work/bases" "$work/updates" "$work/listed"
}

download_release() {
    local encoding
    # The servers keep a separate copy for each content encoding.
    for encoding in identity gzip br; do
        rm -rf -- "$work/cache"
        mkdir -p "$work/cache/noaa"
        # The generator splits an archive that it finds here. It does not
        # download another one.
        curl --silent --show-error --fail --location --proto '=https' --connect-timeout 30 --max-time 900 --retry 3 \
            --header "Accept-Encoding: $encoding" --output "$work/cache/noaa/All_ENCs.incoming" \
            https://www.charts.noaa.gov/ENCs/All_ENCs.zip || continue
        same_release "$work/cache/noaa/All_ENCs.incoming" || continue
        bin/chartplotter --cache-dir "$work/cache" --download-noaa-usa > "$work/log" 2>&1 || { tail -n 5 "$work/log"; continue; }
        # Its index comes from its own download of the polygons.
        native/bbn-pack noaa-verify "$lists" "$work/cache/noaa/catalog-v1.txt" > /dev/null || continue
        return 0
    done
    return 1
}

# Every refresh adds almost 1 GB. Builds accept lists for eight days, and a run
# keeps its copy for two more. Nothing needs an older release after that. An
# unchanged release can keep its first date, so the current one always stays.
prune() {
    local api=/orgs/bareboat-necessities/packages/container/$BBN_CACHE_PACKAGE/versions id
    GH_TOKEN=$cache_token gh api "$api?per_page=100" --jq '.[] |
        select((.created_at | fromdateiso8601) < now-10*86400) |
        select(.metadata.container.tags | all(startswith("noaa-charts-") and .!="noaa-charts-'"$(release_id)"'")) |
        .id' > "$work/old" || return 1
    while IFS= read -r id; do
        [[ $id =~ ^[0-9]+$ ]] || return 1
        GH_TOKEN=$cache_token gh api -X DELETE "$api/$id" > /dev/null || return 1
    done < "$work/old"
}

refresh() {
    work=$(mktemp -d "$PWD/.noaa-XXXXXX")
    trap 'rm -rf -- "$work"' EXIT
    rm -rf -- "$lists"
    native/bbn-pack noaa-lists "$lists"
    if ! download_release; then
        echo "NOAA's lists and charts come from different releases. Nothing stored." >&2
        return 1
    fi
    find "$work/cache/noaa" -type f \( -name '*.lock' -o -name '*.incoming*' \) -delete
    # The lists name the charts, so they become visible last.
    store save "noaa-charts-$(release_id)" "$work/cache/noaa"
    echo "$(date +%s) $(< generator.sha)" > "$lists/stored"
    store save noaa-lists "$lists"
    prune || echo "::warning::Could not remove old NOAA releases"
}

case $operation in
    lists) restore_lists ;;
    charts) restore_charts ;;
    refresh) refresh ;;
    checksum) checksum ;;
    *) exit 2 ;;
esac
