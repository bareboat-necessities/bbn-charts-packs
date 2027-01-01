#!/bin/bash
# Copyright (c) 2026 Mikhail Grushinskiy
# Run after the chart union audit. Count installed components after SQLite
# checkpointing, including file overhead, across the same geographic selection.
set -euo pipefail
reports=$1
baseline=17679077376
total=0
depths=0
vectors=0
times=()
printf '## Pack v5 installed chart storage\n\n'
printf '| Region | Routing bytes | Depth index bytes | Vector bytes | Routing build seconds |\n'
printf '| --- | ---: | ---: | ---: | ---: |\n'
while read -r id; do
    dir="$reports/report-$id"
    row=$(jq -er --arg id "$id" '
      select(.id == $id and .type == "vector" and .version == 5 and
             .routing_schema == 5 and .depth_reference_schema == 5) |
      [.components["routing.sqlite"], .components["depths.sqlite"], .installed_size] |
      select(all(.[]; type == "number" and . > 0 and . == floor)) | @tsv' "$dir/$id.manifest.json")
    read -r routing depth installed <<< "$row"
    seconds=$(awk 'NR==1 && $1 ~ /^wall=[0-9]+([.][0-9]+)?$/ {print substr($1,6)}' "$dir/routing.time")
    test -n "$seconds"
    times+=("$seconds")
    total=$((total+routing))
    depths=$((depths+depth))
    vectors=$((vectors+installed))
    printf '| %s | %d | %d | %d | %.2f |\n' "$id" "$routing" "$depth" "$installed" "$seconds"
done < <(jq -r '.packs[] | select(.type=="vector") | .id' regions/catalog.json)
test "${#times[@]}" -gt 0
sum=$(printf '%s\n' "${times[@]}" | awk '{s+=$1} END {printf "%.2f", s}')
printf '| **Total** | %d | %d | %d | %s |\n\n' "$total" "$depths" "$vectors" "$sum"
printf 'Build seconds are summed across jobs, including parallel jobs.\n\n'
if [[ ${#times[@]} == 18 ]]; then
    awk -v original="$baseline" -v current="$total" 'BEGIN {
        printf "Routing reduction against the December 28 baseline of %.0f bytes is %.2f×. ",original,original/current
        printf "The 5× target of at most %.0f bytes was %s.\n",int(original/5),(current*5<=original ? "met" : "missed")
    }'
fi
