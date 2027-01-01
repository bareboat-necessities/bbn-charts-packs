#!/bin/bash
# Copyright (c) 2026 Mikhail Grushinskiy
# Use a fresh offline registry with no accessible volume beside the test
# manifest. Both decisions must precede any attempt to extract a volume.
set -euo pipefail
reader=$1
terms=$2
manifest=$3
work=$(mktemp -d "$PWD/.consent-XXXXXX")
trap 'rm -rf -- "$work"' EXIT
file="$work/$(basename "$manifest")"
cp "$manifest" "$file"
check_refusal() {
    local expected=$1 rc=0
    shift
    "$reader" --offline --cache-dir "$work/cache" --packs-dir "$work/packs" \
        --install-pack "$file" "$@" > "$work/output" 2>&1 || rc=$?
    if (( rc != expected )); then
        echo "Expected NOAA refusal $expected, received $rc" >&2
        exit 1
    fi
    test -z "$(find "$work/packs" -mindepth 1 -type d -print -quit)"
}
# Say what is missing. A changed reader would otherwise fail without a message.
expect_text() {
    if ! grep -Fq -- "$1" "$work/output"; then
        echo "Reader output lacks: $1" >&2
        exit 1
    fi
}
check_refusal 3
expect_text 'Nothing was installed. If you agree to the terms above, run the same command again with --accept-noaa-enc'
# Compare the contiguous notice byte for byte, including its source URLs.
sed -n '/^NOAA Electronic Navigational Charts$/,$p' "$work/output" > "$work/displayed"
cmp -n "$(wc -c < "$terms")" "$terms" "$work/displayed"
digest=$(sha256sum "$terms" | cut -d' ' -f1)
sed -i "s/$digest/$(printf '%064d' 0)/g" "$file"
check_refusal 1 --accept-noaa-enc
expect_text 'Changed NOAA ENC agreement'
echo "Verified NOAA consent and changed-terms refusals for $(basename "$manifest")"
