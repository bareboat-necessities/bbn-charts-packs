#!/bin/bash
# The generator that pack builds run in CI. Its automatic preparation budget
# suits an onboard computer and admits about one OSEA chart at a time. A runner
# has memory to spare, so allow the largest budget the generator accepts. This
# limits how many charts are prepared at once and does not change their contents.
set -euo pipefail
for argument in "$@"; do
    if [[ $argument == --prepare-cached ]]; then
        set -- "$@" --prepare-memory-mib "${BBN_PREPARE_MIB:-1024}"
        break
    fi
done
exec "$BBN_GENERATOR" "$@"
