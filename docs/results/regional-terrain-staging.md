# Regional terrain validation and publication

The production generator pins the merged Chartplotter commit
`cd7e3113dbd2cb2f38f3d80a28fe9dece2c10bd1`
([#241](https://github.com/bareboat-necessities/bbn-chartplotter/pull/241)).
It includes the terrain acquisition speedups, coarse-band depth support
and the latest harmonic reader. The earlier #241 branch passed all four
native consumer jobs in [run 51137300056](https://github.com/bareboat-necessities/bbn-chartplotter/actions/runs/51137300056).
Fresh native compatibility evidence is required for the merged pin.
The regional jobs independently generate and install the exact production
candidate, check the complete geographic mask, and decode all installed
terrain tiles offline.

The dedicated main-branch regional workflow stores a verified candidate in
a **private draft** only after source-term and catalogue checks. It checks
local volume hashes and GitHub's returned asset hashes. Reports are retained
for 30 days. No draft is made public by the regional build.

To review an individual candidate, inspect the job's completed report,
source inventory, terrain counts, installed results and licensing conditions.
Add its reviewed source IDs, input digest, sources, terrain sources and review
URL to the pinned generator's ledger. Also record the exact report manifest's
SHA-256 as `staged_manifest_sha256`. Commit the unchanged report manifest,
`installed.json`, and `verified.txt` in `docs/results/staged/<pack-id>/`.
The publication workflow on main rechecks the exact review, report and
staged asset digests, avoiding a second terrain build. The normal promotion
checks, including shared catalogue snapshots, dependencies, public release
identity and public readback, still apply. A staging or review failure must
not make a release public.
