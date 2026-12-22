# World shoreline trial with Chartplotter build 956

On December 22, 2026 the [Linux amd64 C++ writer](https://github.com/bareboat-necessities/bbn-charts-packs/commit/7113b6d5d6e9ef1a5a72fc9b25320afce4a70ded) and [Chartplotter 956](https://github.com/bareboat-necessities/bbn-chartplotter/actions/runs/51049592653/job/157618028734) built, installed offline and verified the four prepared levels. This test used local RAM-backed storage. It measures neither Raspberry Pi hardware nor microSD performance.

## Input review

The [catalogue](https://raw.githubusercontent.com/chartcatalogs/catalogs/master/OSMSHP_Catalog.xml) matched the [reviewed OSMSHP digest](../december-source-review.md#shoreline). For each selected archive in [release 2024.4](https://github.com/chartcatalogs/shapefiles/releases/tag/2024.4), we checked the URL and byte count against the release, independently downloaded and hashed the archive, and listed its five members. GitHub supplied sizes but no digest for these older assets. We recalculated SHA-256 for all twenty extracted files in the reader cache. Each matched the reader inventory. All four source fingerprints and editions matched the earlier [51000870383 pilot](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/51000870383). See the [source and volume records](shoreline-956.json).

The [OSM licence](https://www.openstreetmap.org/copyright) and [land polygon terms](https://osmdata.openstreetmap.de/data/land-polygons.html) apply. BBN processes and indexes the polygons as meshes. Keep the adapted database accessible under [ODbL 1.0](https://opendatacommons.org/licenses/odbl/1-0/), retain visible © OpenStreetMap contributors attribution and distribute the [credits](../../LICENSES/credits.md). The notices matched their recorded hashes. For evaluation only. Unsafe for navigation.

| Level | Archive bytes | Source bytes | Mesh database bytes | Land pages | Frames | Prepare s |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| Low | 4,533,544 | 19,055,695 | 3,428,352 | 1,464 | 2,120 | 0.154 |
| Medium | 13,364,844 | 43,919,994 | 12,079,104 | 6,911 | 9,208 | 0.367 |
| High | 137,179,220 | 356,166,261 | 178,839,552 | 24,903 | 27,124 | 4.288 |
| Full | 633,899,372 | 1,892,749,267 | 1,099,620,352 | 94,993 | 392,686 | 43.171 |

## Installation

The first local attempt was killed during compression while the raw sources were still on the RAM-backed filesystem. The writer now removes the scratch cache after moving the prepared files to the payload. That freed 2,311,891,217 bytes of source polygons before compression in this run and kept them out of the offline test. The complete retry took about 128 seconds including downloads. Compression took 5.996 seconds. The single 1,213,267,519-byte volume matched SHA-256 twice. Installation into a Unicode path took 5.912 seconds for 1,293,986,611 installed bytes. Verification took 1.521 seconds. Linux wait4 reported 117,044 KiB peak RSS on the install child, which can include memory inherited before exec. The RAM-backed storage counters do not measure physical writes.

This local verification covers only the recorded world-shapes inputs. It gives no release evidence for world-3d.
