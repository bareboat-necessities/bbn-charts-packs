#!/bin/bash
set -euo pipefail
map=$1
regions=$2
"$map" --preview <"$regions/catalog.json" | cmp - "$regions/coverage.svg"

# Append a synthetic eighth European vector and its terrain counterpart.
# Neither the committed catalogue nor the checked-in SVG should be rewritten.
preview=$(awk '
    /^\{"id":"osea-europe-norway(-3d)?"/ {
        row=$0
        gsub(/osea-europe-norway/, "osea-europe-example", row)
        print row
    }
    { print }
' "$regions/catalog.json" | "$map" --preview)
grep -Fq '>osea-europe-example</text>' <<<"$preview"
if grep -Fq '>osea-europe-example-3d</text>' <<<"$preview"; then exit 1; fi
grep -Fq 'viewBox="0 0 960 1277"' <<<"$preview"
grep -Fq "y='686' width='940'" <<<"$preview"
