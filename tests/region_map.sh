#!/bin/bash
# Copyright (c) 2026 Mikhail Grushinskiy
set -euo pipefail
map=$1
regions=$2
"$map" --preview <"$regions/catalog.json" | cmp - "$regions/coverage.svg"
# Every panel shows land, so that a region can be recognised.
[[ $(grep -c "^<rect x='10' " "$regions/coverage.svg") == $(grep -c "fill-opacity='0.2'/>$" "$regions/coverage.svg") ]]

# Append a synthetic ninth European vector and its terrain counterpart.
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
grep -Fq 'viewBox="0 0 960 1311"' <<<"$preview"
grep -Fq "y='720' width='940'" <<<"$preview"
