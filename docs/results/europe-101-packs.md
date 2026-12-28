# European pack review, 28 December 2026

The [new European source](europe-101.md) is shared across all 16 packs. The generator remains `8dfd3df207e27dbd1deef222a8e935fa4c2a4a84`. [Native reader verification](chart-union-130.md#native-readers) and the [supplement reviews](depth-sources-76.md) still apply. We recalculated the inputs and verified the embedded notice digests against the repository.

## Chart installation

The [vector run](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/52246870167) checked the installed inventories against the prepared ones. We verified the report archive digests and reproduced the coverage audit locally. All 65 pairs of local and installed snapshots had identical SHA-256 digests. Each regional inventory exactly matches the IDs assigned by the native planner. The complete European set contains 19,474 distinct chart views, including 9,126 pairs of Approach and Harbor views. The reference counts below include shared border cells.

| Chart pack | References | Features | Compressed bytes |
| --- | ---: | ---: | ---: |
| `osea-europe-britain` | 3,358 | 1,438,116 | 1,918,049,128 |
| `osea-europe-finland` | 1,900 | 1,144,395 | 1,985,336,193 |
| `osea-europe-north-sea` | 519 | 1,457,364 | 1,850,664,778 |
| `osea-europe-norway` | 1,378 | 980,877 | 1,829,934,031 |
| `osea-europe-norway-north` | 3,455 | 804,210 | 1,927,925,769 |
| `osea-europe-southeast` | 2,557 | 1,021,055 | 1,591,272,333 |
| `osea-europe-southwest` | 5,708 | 1,356,696 | 1,888,827,975 |
| `osea-europe-straits` | 1,422 | 1,270,936 | 1,937,414,472 |

## Polish detail checks

The installed B4 and B5 cell identities include the following locations.

| Pack | Locations |
| --- | --- |
| `osea-europe-straits` | Gdańsk, Gdynia, Hel, Łeba and Ustka |
| `osea-europe-north-sea` | Szczecin and Świnoujście |
| `osea-europe-finland` | Giżycko and Mikołajki |
| `osea-europe-southeast` | Warsaw |

Kołobrzeg has a shared cell in both Straits and North Sea. A shared chart can extend past a region boundary. The [offline viewer](https://github.com/bareboat-necessities/bbn-chartplotter/pull/324) clips shared chart geometry to the installed coverage.

## Regional relief

The [private validation run](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/52250310951) staged these revisions with the same European digest. Each installed terrain report matches the previous report byte for byte. The reports cover the tile index and source inventory. Each approval binds the full new manifest digest and the publication job must verify the staged volumes before promotion.

| Relief pack | Tile references | Zoom 12 | Compressed bytes |
| --- | ---: | ---: | ---: |
| [`osea-europe-britain-3d`](https://github.com/bareboat-necessities/bbn-charts-packs/blob/49efc44242f6c505890a977a52a062f3065ea816/docs/results/staged/osea-europe-britain-3d/review.md) | 182,076 | 135,473 | 272,045,840 |
| [`osea-europe-finland-3d`](https://github.com/bareboat-necessities/bbn-charts-packs/blob/49efc44242f6c505890a977a52a062f3065ea816/docs/results/staged/osea-europe-finland-3d/review.md) | 279,154 | 207,863 | 360,166,571 |
| [`osea-europe-north-sea-3d`](https://github.com/bareboat-necessities/bbn-charts-packs/blob/49efc44242f6c505890a977a52a062f3065ea816/docs/results/staged/osea-europe-north-sea-3d/review.md) | 34,233 | 24,897 | 49,561,439 |
| [`osea-europe-norway-3d`](https://github.com/bareboat-necessities/bbn-charts-packs/blob/49efc44242f6c505890a977a52a062f3065ea816/docs/results/staged/osea-europe-norway-3d/review.md) | 55,794 | 41,023 | 76,383,324 |
| [`osea-europe-norway-north-3d`](https://github.com/bareboat-necessities/bbn-charts-packs/blob/49efc44242f6c505890a977a52a062f3065ea816/docs/results/staged/osea-europe-norway-north-3d/review.md) | 704,710 | 525,837 | 743,576,872 |
| [`osea-europe-southeast-3d`](https://github.com/bareboat-necessities/bbn-charts-packs/blob/49efc44242f6c505890a977a52a062f3065ea816/docs/results/staged/osea-europe-southeast-3d/review.md) | 721,051 | 537,762 | 1,071,901,926 |
| [`osea-europe-southwest-3d`](https://github.com/bareboat-necessities/bbn-charts-packs/blob/49efc44242f6c505890a977a52a062f3065ea816/docs/results/staged/osea-europe-southwest-3d/review.md) | 269,880 | 200,682 | 479,040,581 |
| [`osea-europe-straits-3d`](https://github.com/bareboat-necessities/bbn-charts-packs/blob/49efc44242f6c505890a977a52a062f3065ea816/docs/results/staged/osea-europe-straits-3d/review.md) | 53,729 | 39,305 | 80,401,363 |
