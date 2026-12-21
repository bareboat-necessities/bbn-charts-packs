# Measurements

On 21 December 2026 the Japan source catalogue listed 31 archives. All 31 downloaded files matched the listed SHA-256 values and totaled 84,166,232 bytes. These are already compressed upstream assets. The table measures the incremental effect of wrapping them alone in the BBN format. It excludes prepared meshes, feature databases, network transfer and installation.

These historical source-only measurements used the earlier writer on Linux amd64 with memory-backed storage. Decode time includes a SHA-256 check of the full decompressed stream. Peak RSS covers the entire benchmark process.

| Zstd | Bytes | Encode seconds | Decode and hash seconds | Peak KiB |
| ---: | ---: | ---: | ---: | ---: |
| 6 | 79,912,380 | 0.766 | 0.101 | 19,072 |
| 9 | 79,544,951 | 1.487 | 0.102 | 28,800 |
| 12 | 79,479,876 | 3.510 | 0.126 | 59,520 |
| 15 | 79,451,406 | 9.400 | 0.154 | 84,096 |
| 19 | 79,178,391 | 38.897 | 0.131 | 105,216 |

The provisional level 9 saves 5.49% versus the original files. Level 19 saves another 366,560 bytes but takes 26 times as long to encode in this test. Retest against the complete prepared tree before settling production settings. Physical Pi 4 and Pi 5, microSD, NVMe and native Windows timings remain outstanding.

## C++ writer on a Tokyo Bay sample

Run `bbn-pack benchmark /path/to/closed/sample` on a private copy of a prepared cache with regular files and no links. The writer checkpoints SQLite databases, checks their integrity and sets DELETE journaling. Each level runs in a fresh process and emits a JSON record. Append `--level 9` for one level. The decoder streams the full frame through SHA-256 with a 32 MiB window limit. A failed integrity check aborts the benchmark.

The 21 December 2026 sample contained 19 prepared Tokyo Bay cells across bands 1–5, the inventory, four feature shards and their routing database, and all Japan source packages. Input totaled 146,376,926 bytes. Both writers used identical input bytes on the same Linux amd64 host with memory-backed storage. Each row represents one run. Peak RSS includes compression, SQLite checks and decoding. It cannot establish installer memory use on a Raspberry Pi.

| Writer | Zstd | Compressed bytes | Encode seconds | Decode and hash seconds | Peak KiB |
| --- | ---: | ---: | ---: | ---: | ---: |
| Earlier writer | 9 | 117,051,046 | 3.464 | 0.243 | 32,092 |
| C++ | 6 | 119,032,945 | 1.066 | 0.207 | 80,624 |
| C++ | 9 | 118,060,369 | 1.780 | 0.244 | 103,220 |
| C++ | 12 | 117,945,182 | 2.828 | 0.200 | 226,244 |
| C++ | 15 | 117,846,106 | 11.112 | 0.200 | 174,608 |
| C++ | 19 | 113,461,222 | 49.638 | 0.267 | 239,124 |

At level 9 the C++ writer reduced elapsed time by 48.6% while producing a 0.86% larger download. The level 19 run saved another 4,599,147 bytes compared with C++ level 9 and took 27.9 times as long to encode. Level 9 remains a reasonable starting point until full prepared collections and real device installations have been measured.

## Japan shard replay

[Hosted run 50923433418](https://github.com/bareboat-necessities/bbn-chartplotter/actions/runs/50923433418) replayed 815,892 records from 1,633 Japan cells. The same default profile passed Boston day, dusk and night checks. Times below are index replay, excluding acquisition and mesh compilation.

| Linux host | Prior shards | Prior mean | Four shards | Change | Nearby p50 / p95 |
| --- | ---: | ---: | ---: | ---: | ---: |
| amd64 | 8 | 12.603 s | 13.071 s | +3.7% | 23.45 / 30.57 ms |
| arm64 | 2 | 20.704 s | 18.424 s | −11.0% | 27.55 / 34.12 ms |

The arm64 runner is hosted hardware. No Raspberry Pi results have been collected.

[The first Japan preparation run](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/50923460975/job/157202430439) assigned all 1,633 eligible cells, prepared 815,892 features, and recorded 3.63 seconds for chart acquisition, 51.73 seconds for cold preparation and 0.53 seconds warm. The previous packaging step failed on a locked database. These timings exclude installation and do not establish a usable release.
