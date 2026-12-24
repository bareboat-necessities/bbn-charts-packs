# Regional terrain validation and publication

The production generator pins the merged Chartplotter commit
`e8c72eae61a95e8edb953f84273fe13e74d1a10b`
([#257](https://github.com/bareboat-necessities/bbn-chartplotter/pull/257)).
It prepares `enc-pages-18` meshes. Drafts staged under an earlier pin
cannot be published and are built again.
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

This evidence is for the generator pin, Chartplotter merge commit
`e8c72eae61a95e8edb953f84273fe13e74d1a10b`. Its OSEA reader is identical to
the one in osm-chart-tiles `c2d2934`. The
[reference producer](https://github.com/bareboat-necessities/bbn-chartplotter/actions/runs/51415283778/job/158869633851) built one archive from that exact commit.

| File | SHA-256 |
| --- | --- |
| Reference ZIP | `ee0e33f3412b55836d18004a6d627133c812b806c947dc0ddcc198e73e0bb036` |
| manifests.sha256 | `9f8c4383aef16448cfee2dd70e1de5bae5deef8ae16cfa9f2f9dbb5c695f79ce` |

- [linux-amd64](https://github.com/bareboat-necessities/bbn-chartplotter/actions/runs/51415283778/job/158873149794)
- [windows-amd64](https://github.com/bareboat-necessities/bbn-chartplotter/actions/runs/51415283778/job/158873149671)
- [windows-arm64](https://github.com/bareboat-necessities/bbn-chartplotter/actions/runs/51415283778/job/158873149727)
- [linux-arm64](https://github.com/bareboat-necessities/bbn-chartplotter/actions/runs/51415283778/job/158873149678)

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

With the December 23 tiles the former Norway selection reached
[2,478,959,548 bytes](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/51460303528/job/159027697970).
It is now two selections divided at 65 degrees north, `osea-europe-norway`
and `osea-europe-norway-north`. The limit is unchanged.

## Scheduled updates during a regional build

A weekly job checks the current main terrain run before assigning runners.
It defers only overlapping regional groups that are queued, running or
successful in an active run from the same ISO week with matching generation
inputs. It reconstructs that run’s groups from its own review ledger.
Failed groups, charts and global packs keep their scheduled selection.
Manual builds and pushes of reviewed manifests are unaffected.

When a weekly regional build needs a new review, it saves the validated
volumes in a private draft and retains the held report in the batch
artifact. A staging error fails the batch. The draft still requires an
exact manifest review and the normal promotion checks on main.
