# Regional terrain validation and publication

The production generator pins Chartplotter at `8dfd3df207e27dbd1deef222a8e935fa4c2a4a84`. The jobs below use OSEA 7 and pack format 2.

## Routing data review, December 27, 2026

The 3D packs contain no routing data. They were rebuilt because the catalogue accepts one NOAA release at a time, and the [chart packs with routing data](chart-union-133.md) use a newer one. The [chart input review](chart-union-130.md#native-readers) records the reader evidence for this generator.

This review covers 16 of the 18 packs in [run 52143094918](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/52143094918). Their report archives were downloaded and matched the digests that GitHub reports. For each pack the review then checked the following.

* The input digest equals a separate calculation from the stored NOAA release, the public catalogues and the repository files.
* The definition equals the current region. The publisher's own check recalculated the zoom counts and the tile index digest from the mask.
* The installed report equals the manifest and is byte-identical to the previous installed report. It describes the index and the source inventory, not the payload bytes.
* Names, lengths and SHA-256 digests of the draft assets equal the manifest.
* The embedded notices equal the repository files. The elevation providers have not changed.
* The reader refused the packs with NOAA charts around them without the NOAA agreement.

Together the 16 regions contain 7,425,872 tile references including 5,537,091 at zoom 12, counting overlaps. Their 17 volumes total 9,987,168,761 bytes compressed and 14,682,041,608 bytes installed.

### Britain and Norway

The run above built `osea-europe-britain-3d` and `osea-europe-norway-3d` with the old border at 59.5° N. Those drafts are not approved. [Run 52164145849](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/52164145849) built both again with the border at 57.5° N. They passed the same checks, except that the masks and installed reports are new.

| ID | Tiles | Zoom 12 | Download bytes | Before | Installed bytes |
| --- | ---: | ---: | ---: | ---: | ---: |
| osea-europe-britain-3d | 182,076 | 135,473 | 272053225 | 282312317 | 388072882 |
| osea-europe-norway-3d | 55,794 | 41,023 | 76384678 | 65771949 | 111213824 |

Together both packs cover the same 175,640 zoom 12 tiles as before. A comparison of the tile sets found none lost and none added. The two packs must be published together, because each one covers only its side of the new border. The elevation sources have not changed.

## Version 2 review, December 25, 2026

The [reference producer](https://github.com/bareboat-necessities/bbn-chartplotter/actions/runs/51847663387/job/160292883724) ran on PR head `2a7e014b8cf1e7f599b5b0a0a94ef962d5d0d2af`. That head and the merged pin have the same Git tree, `2b3d43d1364ae6eca9ddfed641548c69b49a4736`. The hosted [Linux amd64](https://github.com/bareboat-necessities/bbn-chartplotter/actions/runs/51847663387/job/160295868393), [Linux arm64](https://github.com/bareboat-necessities/bbn-chartplotter/actions/runs/51847663387/job/160295868402), [Windows amd64](https://github.com/bareboat-necessities/bbn-chartplotter/actions/runs/51847663387/job/160295868372) and [Windows arm64](https://github.com/bareboat-necessities/bbn-chartplotter/actions/runs/51847663387/job/160295868343) logs show the same two SHA-256 digests.

| File | SHA-256 |
| --- | --- |
| Reference ZIP | `2f7c26b400cd0345abb6d6147abccb9e469be7dce3405c4f58be90a9256cb6e9` |
| manifests.sha256 | `8058f574ccf7e895bab986cdd6e8cf47438756d7ba8db5d41cc8cd548d73e2bc` |

The downloaded ZIP, manifest list, four manifests, OSEA fixtures and 20 volumes passed independent hashing. Each reader decoded terrain, read 127 vector meshes and queried four shards. The [chart reports](chart-union-1131.md) were also downloaded after the original chart review. The native union audit reproduced the hosted report. Rehashing the images confirmed all 140 pairs.

For each of the 18 [regional reports](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/51853602363), the review used the repository's C++ generator code to recalculate the input digest and coverage from the stored NOAA release, the three downloaded OSEA 7 catalogues and the shoreline catalogue. Replaying the coverage masks reproduced every zoom count and tile index digest. Each region's chart mask and shared source records matched the published version 2 charts. The installed reports matched the new manifests and remained byte-identical to the preceding installed reports. These reports describe the index and source inventory, not the payload bytes. The new approvals bind each new manifest by its full digest.

Together the regions contain 7,663,793 tile references including 5,713,624 at zoom 12, counting overlaps. The 19 regional volumes total 10,335,351,390 bytes compressed and 15,180,619,750 bytes installed. Provider request totals include the parallel GEBCO workers. The individual [review records](https://github.com/bareboat-necessities/bbn-charts-packs/tree/49efc44242f6c505890a977a52a062f3065ea816/docs/results/staged/) link to the jobs, source conditions, volume digests and offline decode measurements. The [public catalogue](https://github.com/bareboat-necessities/bbn-charts-packs/releases/download/catalog-v2/catalog.json) determines availability.

## Staging and promotion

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

## Native validation on December 24, 2026

The December 24 jobs used the earlier pin `c144b4939d9a01107b6d8c2339e0c884022b39c8`. The
[reference producer](https://github.com/bareboat-necessities/bbn-chartplotter/actions/runs/51628784539/job/159582632398) built one archive from it.

| File | SHA-256 |
| --- | --- |
| Reference ZIP | `d505882470673b2d68695ceb064c32ce4f6e51846b8aae6d5626a1e38d87e136` |
| manifests.sha256 | `c087aa061b210392791361411e9d2ee4e5e2741586198f4900b2dde70b8a5910` |

- [linux-amd64](https://github.com/bareboat-necessities/bbn-chartplotter/actions/runs/51628784539/job/159594191242)
- [windows-amd64](https://github.com/bareboat-necessities/bbn-chartplotter/actions/runs/51628784539/job/159594191206)
- [windows-arm64](https://github.com/bareboat-necessities/bbn-chartplotter/actions/runs/51628784539/job/159594191240)
- [linux-arm64](https://github.com/bareboat-necessities/bbn-chartplotter/actions/runs/51628784539/job/159594191296)

All four hosted readers passed and logged both digests. They ran the same
checks as on December 23. Production regions still require their own installed
reports.

The mesh format stays `enc-pages-18`. Between the two pins, modelled OSEA depths
gained a wider scale range, so chart packs differ from those of the earlier pin.

## Native validation on December 23, 2026

This evidence is for the previous generator pin, Chartplotter merge commit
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

The tiles published later on December 24 made
[Britain](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/51661694666/job/159693121992)
and [Straits](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/51663603709)
exceed the limit, and left Finland just below it. Their northern strips moved to
the two Norway selections. See the [current borders](../../regions/README.md#european-chart-selections).
The relief masks moved with the chart masks.

## Scheduled regional updates

The weekly selection sends regional relief to private trials, separate
from the chart publication matrix. A failed private upload fails its trial.
Only a reviewed push can reuse and promote a regional draft.

The planner compares each weekly selection with the latest main terrain run
using that run’s review ledger, recipe and ISO week. It records overlapping
queued or running IDs in the weekly-terrain-deferred artifact. The next
daily planner checks them again, even for another region’s day. Failed or
cancelled groups return to the trial queue. Successful groups need verified
reports matching the pinned generator, current week and fresh upstream
catalogue digests. Missing or stale results trigger normal incremental
generation. These checks only save duplicate preparation work. They grant
no publication or redistribution permission.
