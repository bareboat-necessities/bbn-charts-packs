# Regional terrain validation and publication

The pinned writer is Chartplotter `c243d4f7aae7d924d3aa80326aa46debddb774db`
(merged in [#241](https://github.com/bareboat-necessities/bbn-chartplotter/pull/241)).
The four native consumer jobs in [run 51137300056](https://github.com/bareboat-necessities/bbn-chartplotter/actions/runs/51137300056)
all accepted the same reference from the workflow's pinned reference writer.
The reference artifact digest is recorded in the ledger. The regional jobs
independently generate and install the exact production candidate, check the
complete geographic mask, and decode all installed terrain tiles offline.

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
