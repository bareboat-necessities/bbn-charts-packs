# Pacific OSEA validation with build 963

On December 22, 2026 we regenerated the four vector regions with [the native writer](https://github.com/bareboat-necessities/bbn-charts-packs/tree/e0b0bb8467358c71e4bfcd1b4270456f877294ec) and [Chartplotter build 963](reader-963.md). Each pack installed in isolation on a Linux amd64 workspace with disk-backed storage. Other pilots were running concurrently. These results do not measure microSD or Raspberry Pi hardware.

| Region | Charts | Features | Compressed bytes | Installed bytes | Source retrieval s | Cold s | Warm s | Compress s | Install s | Verify s | Install peak KiB |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| osea-japan | 1,633 | 832,631 | 876,289,845 | 1,257,421,485 | 28.80 | 45.74 | 1.50 | 14.67 | 9.48 | 4.35 | 69,448 |
| osea-australia-east | 1,490 | 345,294 | 504,963,764 | 686,013,712 | 28.94 | 29.39 | 0.90 | 6.70 | 3.84 | 1.82 | 69,284 |
| osea-australia-west | 1,908 | 207,781 | 374,306,333 | 509,422,839 | 35.29 | 26.20 | 1.03 | 4.50 | 3.59 | 1.30 | 69,148 |
| osea-australia-other | 261 | 33,558 | 80,268,103 | 110,362,005 | 39.31 | 8.36 | 0.30 | 0.93 | 0.69 | 0.49 | 69,328 |

The native [installed coverage audit](pacific-963-coverage.json) recovered all 1,633 Japanese IDs and all 3,582 Australian IDs across five bands. All 77 shared Australian references agreed on their revision. Each installed list matched the expected IDs and the prepared revision map. Each warm profile reported zero decode, mesh and feature commit calls. The time for source retrieval covers source acquisition and checks. The installer times exclude pack download. Peak memory uses the isolated reader measurement.

All four [volume digests and input records](pacific-963-inputs.json) matched the generated files. The 30 [PNG pairs](pacific-963.json) matched the local explicit four-shade rendering and the installed default with terrain and basemap disabled. We rehashed both images in each pair. Compared with build 956, 25 frames remained identical. All five Fremantle differences were confined to the footer at pixel x=238, y=621, width 346 and height 11. The [updated wording](https://github.com/bareboat-necessities/bbn-chartplotter/pull/227) identifies partially surveyed coverage and keeps the navigation warning and credits.

## Source review

The current [Japan](https://github.com/bareboat-necessities/osm-chart-tiles/releases/tag/tiles-japan-catalog-v6) and [Australia](https://github.com/bareboat-necessities/osm-chart-tiles/releases/tag/tiles-australia-catalog-v6) catalogue digests matched the locally hashed catalogues and all four manifests. The source generations matched the [previous review](pacific-956.md). Across [33 source releases](pacific-963-assets.json) every file name, public URL, uploaded state, size and SHA-256 agreed with the source inventory. Japan had 160 files totalling 86,903,424 bytes. Australia had 490 files totalling 89,068,280 bytes. These totals count each upstream asset once.

The [source conditions](../december-source-review.md) remain scoped to the identified OSEA adaptations, including the national and Perth grids from Geoscience Australia, NIED GtTM and GEBCO. All four notice hashes in each manifest matched the repository files. Preserve the [credits](../../LICENSES/credits.md), [source notices](../../LICENSES/OSEA-NOTICES.md), ODbL availability, model resolution and datum caveats, modification disclosures and non-navigation warnings. This review covers these four vector inputs only. It does not authorize redistribution of individual surveys, relief products or the IHO portrayal catalogue.
