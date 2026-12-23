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
The PR planner verifies the committed manifest digest, installation report
and completion marker before it skips generation. A rebuilt pack with
different manifest bytes requires a fresh review, even when the source
catalogues and terrain source list match. The same manifest check runs
before upload and again before promotion.

The publication workflow on main rechecks the exact review, report and
staged asset digests, avoiding a second terrain build. The normal promotion
checks, including shared catalogue snapshots, dependencies, public release
identity and public readback, still apply. A staging or review failure must
not make a release public.

## Native validation on December 23, 2026

This evidence is for the next generator pin, Chartplotter merge commit
`b61619e504fb97855c3194d2660e943723435e66`
([#247](https://github.com/bareboat-necessities/bbn-chartplotter/pull/247)). Its OSEA
reader is identical to the one in osm-chart-tiles `05b6af4`. The
[reference producer](https://github.com/bareboat-necessities/bbn-chartplotter/actions/runs/51256045020/job/158326599044) built one archive from that exact commit.

| File | SHA-256 |
| --- | --- |
| Reference ZIP | `171655f7eca9b1009e7de12a99151cac6e1decc9e9a3ba744cecce3f133622c2` |
| manifests.sha256 | `29bd7ee19aaa326a44b0ee6286bc5b921806f76b142c50a08081531eb5ffd844` |

- [linux-amd64](https://github.com/bareboat-necessities/bbn-chartplotter/actions/runs/51256045020/job/158331656825)
- [windows-amd64](https://github.com/bareboat-necessities/bbn-chartplotter/actions/runs/51256045020/job/158331656726)
- [windows-arm64](https://github.com/bareboat-necessities/bbn-chartplotter/actions/runs/51256045020/job/158331656741)
- [linux-arm64](https://github.com/bareboat-necessities/bbn-chartplotter/actions/runs/51256045020/job/158331656729)

All four hosted readers passed and logged both digests. They read 127 vector
meshes, queried four feature shards, decoded terrain and four basemap levels,
and ran the harmonic calculations. These tests establish reader compatibility
only. Production regions still require their own installed reports.

## Native validation on December 22, 2026

The [reference producer](https://github.com/bareboat-necessities/bbn-chartplotter/actions/runs/51152616223/job/157976831698) built one archive. The
[temporary branch comparison](https://github.com/bareboat-necessities/bbn-chartplotter/compare/cd7e3113dbd2cb2f38f3d80a28fe9dece2c10bd1...a91764d69fa37ed6f36b37b7613e1433c2cd6e68)
shows the only difference from the pinned commit is the workflow push trigger.
The synthetic reference manifests identify that trigger commit.

| File | SHA-256 |
| --- | --- |
| Reference ZIP | `638187bb97485bb3debbdc0428c445f8ebe81614d90ec7fd3bdfbac00d768d61` |
| manifests.sha256 | `1d68746e28c9a27d045e5d71b731bfc7b1bebc382f47d5b054467b8a89330558` |

- [linux-amd64](https://github.com/bareboat-necessities/bbn-chartplotter/actions/runs/51152616223/job/157983106365)
- [windows-amd64](https://github.com/bareboat-necessities/bbn-chartplotter/actions/runs/51152616223/job/157983106436)
- [windows-arm64](https://github.com/bareboat-necessities/bbn-chartplotter/actions/runs/51152616223/job/157983106462)
- [linux-arm64](https://github.com/bareboat-necessities/bbn-chartplotter/actions/runs/51152616223/job/157983106486)

All four hosted readers logged both digests. The extracted archive passed
independent checks of all four manifests, twenty volumes and the OSEA
catalogue and depth fixture. Readers checked 127 vector meshes, queries
across four feature shards, terrain decoding, four basemap levels and
harmonic calculations. These tests establish reader compatibility only.
Production regions still require their own zoom-12 installed reports.

## European aggregate size check

[The Norway trial](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/51152563823/job/157984451742)
retained 2,873 charts and matched all ten views but produced 2,000,657,319
compressed bytes. When a European vector archive reaches 2,000,000,000
bytes at level 9, the generator now retries compression once at level 19
from the same payload. It compares the uncompressed content digest and
uses the final volumes for installation, visual comparisons and verification.
The aggregate limit remains strict. This does not change the regional masks,
terrain inputs or current public releases.
