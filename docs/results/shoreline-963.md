# Worldwide shoreline, build 963

The [native writer](https://github.com/bareboat-necessities/bbn-charts-packs/commit/e0b0bb8467358c71e4bfcd1b4270456f877294ec) and [Debian build 963](reader-963.md) prepared and installed the four world basemap levels on December 22, 2026. The [manifest records](shoreline-963.json) identify the source versions and the single verified volume.

| Level | Land pages | Frames | Prepared bytes | Mesh build s |
| --- | ---: | ---: | ---: | ---: |
| Low | 1,464 | 2,120 | 3,428,352 | 0.149 |
| Medium | 6,911 | 9,208 | 12,079,104 | 0.396 |
| High | 24,903 | 27,124 | 178,839,552 | 4.662 |
| Full | 94,993 | 392,686 | 1,099,620,352 | 53.115 |

After export, the writer removed the source polygons before compression and offline installation. The single volume measured 1,213,267,522 bytes for 1,293,986,611 installed bytes. Compression took 13.60 s. Installation took 5.44 s at 39,804 KiB peak RSS. Verification took 1.73 s at 34,992 KiB peak RSS. These timings exclude transfer. They are from Linux amd64 on disk-backed workspace storage.

The [catalogue](https://raw.githubusercontent.com/chartcatalogs/catalogs/master/OSMSHP_Catalog.xml) SHA-256 and all four edition 2024.4 source fingerprints matched the [source inventory](shoreline-956.json). For each selected archive, the public [release](https://github.com/chartcatalogs/shapefiles/releases/tag/2024.4) URL, uploaded state and byte count matched. We independently downloaded and rehashed all four archives again. Their exact SHA-256 values matched the previously inspected inputs. The installed notice digests matched the repository. Keep the [ODbL and attribution conditions](shoreline-956.md#input-review) and the visible OpenStreetMap contributors credit. This review covers only world-shapes.
