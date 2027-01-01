#!/bin/bash
# Copyright (c) 2026 Mikhail Grushinskiy
# Keep relief inputs of fixed editions in a private registry, so that a build
# neither waits for the providers' servers nor cuts the same rasters again.
# noaa-files.sh keeps NOAA's charts in a second package the same way.
#
#   relief-cache.sh restore NAME DIRECTORY   Fill an absent directory.
#   relief-cache.sh save NAME DIRECTORY      Store every file below it.
#
# Any miss or failure leaves the original source in use. The generator checks
# each restored raster again before a pack uses it.
set -euo pipefail
set +x
umask 022
operation=${1:-} name=${2:-} directory=${3:-}
[[ $name =~ ^[a-z0-9][a-z0-9.-]{0,120}$ && -n $directory ]] || exit 2
token=${RELIEF_CACHE_TOKEN:-}
unset RELIEF_CACHE_TOKEN
if [[ -z $token ]]; then echo "Private relief cache not used"; exit 1; fi
owner=bareboat-necessities package=${BBN_CACHE_PACKAGE:-bbn-relief-sources}
[[ $package =~ ^bbn-[a-z-]+$ ]] || exit 2
registry=${BBN_RELIEF_REGISTRY:-https://ghcr.io}
# A registry upload may take ten minutes at most. Smaller layers also transfer
# side by side.
layer_bytes=${BBN_RELIEF_LAYER_BYTES:-1073741824}
transfers=${BBN_RELIEF_TRANSFERS:-6}
manifest_type=application/vnd.oci.image.manifest.v1+json
work=$(mktemp -d "${directory%/}.cache-XXXXXX")
trap 'rm -rf -- "$work"' EXIT

# Keep credentials off the command line. curl drops them on a redirect to
# another host, which is how the registry serves its layers.
request() {
    local authorization=$1
    shift
    curl --config <(printf 'header = "Authorization: %s"\n' "$authorization") --silent --show-error --fail \
        --location --connect-timeout 20 --speed-limit 65536 --speed-time 60 "$@"
}
sign_in() {
    local basic
    basic=$(printf '%s:%s' "${GITHUB_ACTOR:-github-actions}" "$token" | base64 -w0)
    bearer=$(request "Basic $basic" --max-time 30 --retry 3 \
        "$registry/token?service=ghcr.io&scope=repository:$owner/$package:$1" |
        jq -er '.token | select(test("^[A-Za-z0-9._~+/=-]+$"))')
}
blobs=$registry/v2/$owner/$package/blobs
manifests=$registry/v2/$owner/$package/manifests

# One layer holds either a tar archive or one part of a large file.
fetch_layer() {
    local digest=$1 path=$2 offset=$3 attempt sum
    for attempt in 1 2 3; do
        sum=$(mktemp "$work/sum-XXXXXX")
        if request "Bearer $bearer" --max-time 900 "$blobs/$digest" |
            tee >(sha256sum > "$sum.part"; mv "$sum.part" "$sum.done") | zstd -dcq |
            if [[ -n $path ]]; then
                dd of="$work/files/$path" bs=4M iflag=fullblock seek="$offset" oflag=seek_bytes conv=notrunc status=none
            else
                tar -xf - -C "$work/files" --no-same-owner --no-same-permissions -m
            fi
        then
            # The checksum process can outlive the pipeline for a moment.
            for _ in {1..100}; do [[ -e $sum.done ]] && break; sleep 0.1; done
            if [[ $(cut -d' ' -f1 "$sum.done" 2> /dev/null) == "${digest#sha256:}" ]]; then return 0; fi
        fi
        sleep "$attempt"
    done
    echo "Could not restore layer $digest" >&2
    return 1
}

# Run a command for each line of standard input, a few at a time. "wait -n"
# can forget a process that already ended, so wait for them by number.
side_by_side() {
    local line status=0
    local -a fields pids=()
    while IFS= read -r line; do
        # Tabs are white space to read, which would merge empty fields.
        IFS='|' read -ra fields <<< "${line//$'\t'/|}"
        if (( ${#pids[@]} >= transfers )); then
            wait "${pids[0]}" || status=1
            pids=("${pids[@]:1}")
        fi
        if (( status )); then break; fi
        "$@" "${fields[@]}" < /dev/null &
        pids+=("$!")
    done
    for line in "${pids[@]}"; do wait "$line" || status=1; done
    return "$status"
}

# Runs inside a condition, where Bash ignores "set -e". Check every step.
restore() {
    local free
    [[ ! -e $directory ]] || exit 2
    sign_in pull || return 1
    request "Bearer $bearer" --max-time 60 --retry 2 -H "Accept: $manifest_type" "$manifests/$name" \
        > "$work/manifest.json" 2> /dev/null || { echo "No private copy of $name"; return 1; }
    # Digests name the layers. Only plain relative paths may name a file.
    jq -er '.layers | if length>0 then .[] else error("empty") end |
        (.annotations // {}) as $a | ($a["org.bbn.path"] // "") as $path | ($a["org.bbn.offset"] // "0") as $offset |
        if (.digest | test("^sha256:[0-9a-f]{64}$")) and ($offset | test("^[0-9]{1,15}$")) and
           ($path | test("^([A-Za-z0-9_-][A-Za-z0-9._-]*(/[A-Za-z0-9_-][A-Za-z0-9._-]*)*)?$"))
        then [.digest,$path,$offset] | @tsv else error("unexpected layer") end' "$work/manifest.json" > "$work/layers" &&
        bytes=$(jq -er '.annotations["org.bbn.bytes"] | select(test("^[0-9]{1,15}$"))' "$work/manifest.json") || return 1
    free=$(df --output=avail -B1 "$work" | tail -n 1)
    if (( ${free//[!0-9]/} < bytes + (${BBN_RELIEF_FREE_GIB:-20} << 30) )); then
        echo "Too little space for the private copy of $name"
        return 1
    fi
    mkdir "$work/files" || return 1
    cut -f2 "$work/layers" | sort -u | while IFS= read -r path; do
        if [[ -n $path ]]; then mkdir -p "$work/files/$(dirname "$path")" && : > "$work/files/$path" || exit 1; fi
    done || return 1
    side_by_side fetch_layer < "$work/layers" || return 1
    if [[ -n $(find "$work/files" ! -type f ! -type d -print -quit) ]] ||
       [[ $(find "$work/files" -type f -printf '%s\n' | awk '{n+=$1} END {printf "%.0f",n}') != "$bytes" ]]; then
        echo "Unexpected content in the private copy of $name"
        return 1
    fi
    mv "$work/files" "$directory"
}

visibility() {
    GH_TOKEN=$token gh api "/orgs/$owner/packages/container/$package" --jq .visibility 2> /dev/null || :
}

upload() {
    local file=$1 digest=$2 attempt location
    for attempt in 1 2 3; do
        if request "Bearer $bearer" --max-time 60 --head --output /dev/null "$blobs/$digest" 2> /dev/null; then return 0; fi
        location=$(request "Bearer $bearer" --max-time 60 --request POST --data '' --dump-header - --output /dev/null \
            "$blobs/uploads/" | tr -d '\r' | sed -n 's/^[Ll]ocation: //p' | tail -n 1) || location=
        if [[ $location == /* ]]; then location=$registry$location; fi
        # Never send the credential anywhere else.
        if [[ $location == "$registry"/* ]]; then
            if [[ $location == *\?* ]]; then location+='&'; else location+='?'; fi
            if request "Bearer $bearer" --max-time 600 -H 'Content-Type: application/octet-stream' \
                --upload-file "$file" --output /dev/null "${location}digest=$digest"; then return 0; fi
        fi
        sleep $((5*attempt))
    done
    echo "Could not upload a layer of $name" >&2
    return 1
}

put_manifest() {
    local attempt
    for attempt in 1 2 3; do
        if request "Bearer $bearer" --max-time 60 --request PUT -H "Content-Type: $manifest_type" \
            --data-binary "@$1" --output /dev/null "$manifests/$2"; then return 0; fi
        sleep $((5*attempt))
    done
    return 1
}

# describe FILE KIND: print the descriptor that a manifest holds for a file
describe() {
    jq -nc --arg type "$2" --arg digest "sha256:$(sha256sum "$1" | cut -d' ' -f1)" --argjson size "$(stat -c %s "$1")" \
        '{mediaType:$type,digest:$digest,size:$size}'
}

store_layer() {
    local number=$1 path=${2:-} offset=${3:-0} length=${4:-0} file="$work/layer-$1" layer digest
    if [[ -n $path ]]; then
        dd if="$directory/$path" bs=4M iflag=fullblock,skip_bytes,count_bytes skip="$offset" count="$length" status=none
    else
        # The same files always give the same layer, which is then kept.
        tar -cf - -C "$directory" --no-recursion --owner=0 --group=0 --numeric-owner --mode=644 --mtime=@0 \
            --verbatim-files-from -T "$work/list-$number"
    fi | zstd -cq -3 > "$file"
    layer=$(describe "$file" application/vnd.oci.image.layer.v1.tar+zstd)
    if [[ $(visibility) != private ]]; then echo "The package is not private" >&2; return 1; fi
    digest=$(jq -r .digest <<< "$layer")
    upload "$file" "$digest" || return 1
    rm -- "$file"
    jq -c --arg path "$path" --arg offset "$offset" \
        'if $path=="" then . else .annotations={"org.bbn.path":$path,"org.bbn.offset":$offset} end' \
        <<< "$layer" > "$work/stored-$number"
}

publish() {
    local tag=$1 layers=$2 bytes=$3
    jq -nc '{architecture:"amd64",os:"linux",config:{Labels:{
        "org.opencontainers.image.description":"Source files for BBN pack builds. Not for navigation."}},
        rootfs:{type:"layers",diff_ids:[]}}' > "$work/config-$tag"
    local config
    config=$(describe "$work/config-$tag" application/vnd.oci.image.config.v1+json)
    upload "$work/config-$tag" "$(jq -r .digest <<< "$config")"
    jq -nc --argjson config "$config" --slurpfile layers "$layers" --arg bytes "$bytes" --arg type "$manifest_type" \
        '{schemaVersion:2,mediaType:$type,config:$config,layers:$layers,annotations:{"org.bbn.bytes":$bytes}}' \
        > "$work/manifest-$tag"
    put_manifest "$work/manifest-$tag" "$tag"
}

# Upload only a notice until GitHub confirms that the package is private.
require_private() {
    if [[ $(visibility) != private ]]; then
        echo 'Source files for BBN pack builds. Not for navigation.' > "$work/NOTICE"
        tar -cf - -C "$work" --owner=0 --group=0 --mtime=@0 NOTICE | zstd -cq > "$work/marker"
        describe "$work/marker" application/vnd.oci.image.layer.v1.tar+zstd > "$work/marker.json"
        upload "$work/marker" "$(jq -r .digest "$work/marker.json")"
        publish privacy-check "$work/marker.json" 0
        for _ in {1..8}; do
            if [[ $(visibility) == private ]]; then return 0; fi
            sleep "${BBN_RELIEF_POLL_SECONDS:-5}"
        done
        echo "Private visibility not verified. No source files uploaded." >&2
        return 1
    fi
}

save() {
    [[ -d $directory ]] || exit 2
    sign_in pull,push
    require_private
    (cd "$directory" && find . -type f -printf '%s\t%P\n') | LC_ALL=C sort -t $'\t' -k2 > "$work/files"
    [[ -s $work/files ]]
    bytes=$(awk -F '\t' '{n+=$1} END {printf "%.0f",n}' "$work/files")
    # Split large files. Fill one archive after another with the small ones.
    awk -F '\t' -v limit="$layer_bytes" -v work="$work" '
        function next_layer() { number++; return sprintf("%05d",number) }
        $1>limit { for (at=0; at<$1; at+=limit)
                printf "%s\t%s\t%.0f\t%.0f\n",next_layer(),$2,at,(at+limit<$1 ? limit : $1-at); next }
        !list || used+$1>limit { list=next_layer(); used=0; print list }
        { used+=$1; print $2 > (work "/list-" list) }' "$work/files" > "$work/plan"
    side_by_side store_layer < "$work/plan"
    cat "$work"/stored-* > "$work/layers.json"
    if [[ $(visibility) != private ]]; then echo "The package is not private" >&2; return 1; fi
    publish "$name" "$work/layers.json" "$bytes"
}

started=$SECONDS bytes=0
case $operation in
    restore) if ! restore; then echo "Using original sources instead of $name"; exit 1; fi ;;
    save) save ;;
    *) exit 2 ;;
esac
echo "Private cache: $operation $name, $((bytes >> 20)) MiB in $((SECONDS-started)) s"
