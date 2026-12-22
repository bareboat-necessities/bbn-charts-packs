# World shoreline on build 967

On December 22, 2026 the [build 967 reader](reader-967.md) installed and verified all four prepared levels on Linux amd64. The [manifest extract](shoreline-967.json) records the generator, source fingerprints, notices, manifest digest and single verified volume. This local test covers world-shapes only.

| Level | Land pages | Frames | Prepared bytes | Build seconds |
| --- | ---: | ---: | ---: | ---: |
| Low | 1,464 | 2,120 | 3,428,352 | 0.144 |
| Medium | 6,911 | 9,208 | 12,079,104 | 0.369 |
| High | 24,903 | 27,124 | 178,839,552 | 5.940 |
| Full | 94,993 | 392,686 | 1,099,620,352 | 49.716 |

Compression took 14.51 seconds. Installation expanded 1,213,267,524 bytes to 1,293,986,611 bytes in 12.74 seconds with 39,752 KiB peak RSS. Verification took 2.78 seconds with 35,120 KiB peak RSS. The coverage matches world-3d.

## Source review

The live [OSMSHP catalogue](https://raw.githubusercontent.com/chartcatalogs/catalogs/master/OSMSHP_Catalog.xml) and the generation copy both hashed to `0119302102ff115f239371dd155f2dd7103e2d62c01cede74ca3d024a9311266`. The four 2024.4 archive addresses and sizes matched the uploaded assets. Independent downloads matched the [recorded lengths and SHA-256 hashes](shoreline-956.json) of all four archives. The new export also matched all 20 component records except for local extraction times, which are excluded from the pack. Only the prepared basemap directory is distributed.

Keep the [source attribution and ODbL terms](shoreline-956.md#input-review), including visible credit to OpenStreetMap contributors. See the [pack credits](../../LICENSES/credits.md). This review is limited to the source identities in the linked build 967 record.
