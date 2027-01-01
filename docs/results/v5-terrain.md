# Regional terrain review for Pack v5

[Regional validation](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/52386741077) used the same generator as the [23 published chart and support entries](v5-charts.md). The [size and timing report](v5-production.md) compares both groups with the December 28 baseline.

## Review scope

The regional masks match the paired chart definitions. Each installed terrain inventory agrees with its manifest and the previous release on the tile index digest, all 13 zoom counts, maximum zoom 12, and the list of source, edition and datum combinations. The production jobs installed, verified and decoded each region offline. The stored terrain contains elevation data and notices. Original chart depths remain in the companion vector packs.

The input digests were recalculated using the pinned generator, region definitions, reviewed source snapshots, code and notices. The reviewed NOAA release and OSEA catalogues match the chart build wherever their coverage is required. The regional elevation inventories match the prior review of GEBCO, Copernicus and NOAA regional relief. The [attributions](../../LICENSES/TERRAIN.md), [source restrictions](../redistribution.md) and [release notices](../release-notices.md) apply. This product is for evaluation only and is unsuitable for navigation or safe clearance decisions.

Each report archive matched its GitHub SHA-256 digest. The draft volume sizes and digests and exact manifest bytes matched the staged release metadata. The [review ledger](../../reviews.json) binds each manifest digest, input digest, provider set and source requirements to this build. The promotion workflow checks the draft assets again before catalogue publication.

| Pack and manifest | Batch | Tiles | Zoom 12 | Source combinations | Decode seconds |
| --- | ---: | ---: | ---: | ---: | ---: |
| [noaa-east-3d](staged/noaa-east-3d/noaa-east-3d.manifest.json) | 5 | 237,050 | 176,159 | 39 | 4.12 |
| [noaa-gulf-3d](staged/noaa-gulf-3d/noaa-gulf-3d.manifest.json) | 5 | 65,622 | 48,285 | 13 | 1.17 |
| [noaa-lakes-rivers-3d](staged/noaa-lakes-rivers-3d/noaa-lakes-rivers-3d.manifest.json) | 4 | 155,712 | 115,065 | 32 | 1.69 |
| [noaa-north-3d](staged/noaa-north-3d/noaa-north-3d.manifest.json) | 1 | 2,187,602 | 1,637,296 | 23 | 29.18 |
| [noaa-pacific-3d](staged/noaa-pacific-3d/noaa-pacific-3d.manifest.json) | 5 | 823,450 | 613,472 | 27 | 14.10 |
| [noaa-west-3d](staged/noaa-west-3d/noaa-west-3d.manifest.json) | 6 | 171,332 | 127,171 | 34 | 2.36 |
| [osea-australia-east-3d](staged/osea-australia-east-3d/osea-australia-east-3d.manifest.json) | 4 | 106,087 | 78,507 | 13 | 1.21 |
| [osea-australia-other-3d](staged/osea-australia-other-3d/osea-australia-other-3d.manifest.json) | 3 | 993,670 | 740,973 | 15 | 13.41 |
| [osea-australia-west-3d](staged/osea-australia-west-3d/osea-australia-west-3d.manifest.json) | 5 | 147,048 | 108,982 | 13 | 2.61 |
| [osea-europe-britain-3d](staged/osea-europe-britain-3d/osea-europe-britain-3d.manifest.json) | 6 | 182,076 | 135,473 | 13 | 2.50 |
| [osea-europe-finland-3d](staged/osea-europe-finland-3d/osea-europe-finland-3d.manifest.json) | 5 | 279,154 | 207,863 | 14 | 4.99 |
| [osea-europe-north-sea-3d](staged/osea-europe-north-sea-3d/osea-europe-north-sea-3d.manifest.json) | 6 | 34,233 | 24,897 | 13 | 0.49 |
| [osea-europe-norway-3d](staged/osea-europe-norway-3d/osea-europe-norway-3d.manifest.json) | 6 | 55,794 | 41,023 | 13 | 0.78 |
| [osea-europe-norway-north-3d](staged/osea-europe-norway-north-3d/osea-europe-norway-north-3d.manifest.json) | 3 | 704,710 | 525,837 | 15 | 9.58 |
| [osea-europe-southeast-3d](staged/osea-europe-southeast-3d/osea-europe-southeast-3d.manifest.json) | 2 | 721,051 | 537,762 | 15 | 7.98 |
| [osea-europe-southwest-3d](staged/osea-europe-southwest-3d/osea-europe-southwest-3d.manifest.json) | 4 | 269,880 | 200,682 | 14 | 2.76 |
| [osea-europe-straits-3d](staged/osea-europe-straits-3d/osea-europe-straits-3d.manifest.json) | 6 | 53,729 | 39,305 | 13 | 0.75 |
| [osea-japan-3d](staged/osea-japan-3d/osea-japan-3d.manifest.json) | 4 | 475,542 | 354,835 | 14 | 5.05 |

The 7,663,742 tile references include shared coverage between regions. Decode times were measured on hosted Linux amd64 runners. Physical Raspberry Pi performance and visual seam quality were outside this check.

| Batch report | SHA-256 |
| --- | --- |
| [trials-report-terrain-1](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/52386741077/artifacts/18091677702) | `6baa07e94e378894940803e1cd2dddf9fc77b3d94b12001a6d9ea10cf4b5603e` |
| [trials-report-terrain-2](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/52386741077/artifacts/18090532715) | `fed71367d1d05aeb3f6074dd8477f9af612e7de1921d2bf3f9d2c340917ccad0` |
| [trials-report-terrain-3](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/52386741077/artifacts/18092851324) | `975e2d9a3ae98943458ec5d96fdc89a9624fc597760996dd15abc44c4ab03355` |
| [trials-report-terrain-4](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/52386741077/artifacts/18089764521) | `5a6f28b5f42c21745f0accc558468c33c9890d018f0a81da4310f7a50e79b5bd` |
| [trials-report-terrain-5](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/52386741077/artifacts/18093257547) | `c94ccadfd9d59c5385b37c3f83cd41ad895eb6ba2b6652efe8d464866162641b` |
| [trials-report-terrain-6](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/52386741077/artifacts/18090896615) | `748474340a3f85af1a5c2fb7a0070477a1d277d9efbded4f874148b8b39a3448` |

## January 1, 2027 NOAA approval

Copyright headers changed the input digests without changing generated data. The [regional run](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/53188234831) staged these four packs. Each installed report is byte-identical to the prior review, including the index digest, coverage by zoom and sources. Attribution, notices and source snapshots equal the public manifests. The run rejected 12 other regions, because the live OSEA catalogues name a newer edition than the approved one. They need a separate review.

| Pack | Revision | Terrain tiles | Input SHA-256 |
| --- | --- | ---: | --- |
| [noaa-east-3d](staged/noaa-east-3d/noaa-east-3d.manifest.json) | 20270101200608-c271090e17a7 | 237,050 | `c271090e17a790043dfa118a0f2f31d5a51d7eac372577f0edecf1a0ca39577e` |
| [noaa-gulf-3d](staged/noaa-gulf-3d/noaa-gulf-3d.manifest.json) | 20270101202026-5fe5d74a05e0 | 65,622 | `5fe5d74a05e0b980f9db85123258d6796a04a2de3c5c060bcd467da5fdd5255b` |
| [noaa-lakes-rivers-3d](staged/noaa-lakes-rivers-3d/noaa-lakes-rivers-3d.manifest.json) | 20270101194833-669f716df095 | 155,712 | `669f716df095e7df2c53557e5bcf3f6b03713dcf5fa40b60692d0db989c8a886` |
| [noaa-west-3d](staged/noaa-west-3d/noaa-west-3d.manifest.json) | 20270101193904-9b359710d3bc | 171,332 | `9b359710d3bc8ee90c798b59285b6716c308d4dd1041d28b0876b4e46fe8788c` |
