# Measurements

## Hosted pilot at 6934e50

[Generation run 50933772699](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/50933772699) used Linux amd64 and Chartplotter 6577415. The following timings are seconds. Installation reused the prepared portrayal catalogue. The comparison checks identical PNG hashes on this runner. No Raspberry Pi storage or GPU performance is inferred.

| Metric | Japan | NOAA East |
|---|---:|---:|
| Chart IDs | 1,633 | 3,675 |
| Feature records | 815,892 | 2,058,057 |
| Cached .pack and .zip bytes including portrayal | 84,855,986 | 378,147,507 |
| Source acquisition and filtering | 1.005 | 9.390 |
| Cold preparation | 38.34 | 240.87 |
| Warm preparation | 0.37 | 0.95 |
| Packaging | 7.91 | 38.46 |
| Compressed bytes | 850,241,084 | 3,331,558,079 |
| Installed bytes | 1,217,518,663 | 5,067,079,869 |
| Installation | 4.45 | 29.30 |
| Installation peak KiB | 93,784 | 93,532 |
| Verification | 2.38 | 14.03 |
| Identical PNG pairs | 10/10 | 15/15 |

NOAA East spans two volumes of 1,887,436,800 and 1,444,121,279 bytes. The NOAA planner found zero unassigned IDs across 7,114 eligible cells. Only the eastern selection was prepared in this run. Japan had zero unassigned IDs. Peru acquired 104 sheets, took 22.74 seconds including direct acquisition, occupied 319,527,753 bytes in the relocated directory and passed offline verification. Brazil exposed a distinction between 550 supported chart identities and 616 panel footprints. Six other source sheets have no supported datum. The original Brazil job failed and requires a new validation run.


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

## Follow-up measurements

[NOAA East preparation](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/50923460975/job/157202430572) assigned 3,675 charts from the 7,114-cell inventory, recording 2,058,057 features. The initial run used 18.07 seconds for acquisition and 308.37 / 1.18 seconds for cold / warm preparation. The same database lock blocked the earlier writer.

On the same Tokyo Bay input used above, alternating the initial C++ writer and the version with parallel database checks yielded 1.385 / 1.062, 1.371 / 1.298 and 1.265 / 1.360 seconds. Median elapsed time decreased 5.3%. All six runs produced 118,060,369 bytes. These short timings vary with host load.

## Full Japan native replay

A Linux amd64 development run on memory-backed storage used 31 verified OSEA v6 source archives totaling 84,166,232 bytes. A local test adapter supplied the cached assets and official IHO ZIP instead of accessing the network. The test used the locally built reader and native writer. This private development artifact is ineligible for publication. The build had local changes beyond the generator pin. The test excludes network latency, physical device writes and real Raspberry Pi measurements.

All 1,633 selected charts were prepared and found again after installation, with 815,892 features. The single level 9 volume measured 849,605,722 bytes. Its 6,572 files measured 1,217,977,415 bytes installed. Dataset generations occupied 598,563,439 bytes. The four feature shards occupied 137,572,352, 128,352,256, 128,282,624 and 135,122,944 bytes.

| Step | Wall seconds | Peak KiB |
| --- | ---: | ---: |
| Shared symbol preparation | 4.12 | 122,948 |
| Cold chart preparation | 38.44 | 263,084 |
| Warm check | 0.48 | 84,716 |
| Integrity checks and packaging | 9.28 | 120,900 |
| Offline install with existing symbols | 5.93 | 70,300 |
| Separate full verification | 3.30 | 36,304 |

The [ten PNG comparisons](results/japan-visual.json) matched, with no chart preprocessing logged. Installed day snapshots including process startup, software Vulkan rendering and PNG output took 0.67 seconds for Tokyo Bay and 0.35 seconds for Osaka.

## Native universal fixture (hosted CI)

[Linux amd64 generation, run 50929951628](https://github.com/bareboat-necessities/bbn-chartplotter/actions/runs/50929951628) used the C++ writer to generate four synthetic packs once. The SHA-256 of the ordered manifest checksum list is `909e647b735b6325200013fa04a6b5895801642e00dc99fea14685aebf706751`.

| Fixture | Compressed bytes | Installed bytes | Files |
| --- | ---: | ---: | ---: |
| 127 vector charts | 54,502 | 1,344,631 | 641 |
| Terrain | 3,677 | 24,584 | 2 |
| Tides/currents | 925 | 40,992 | 2 |
| Five basemap levels | 30,421 | 249,856 | 5 |

All four hosted native readers (Linux amd64 and arm64, Windows amd64 and arm64) verified all four manifest hashes, read all 127 vector meshes and queried four shards, decoded terrain and all five basemap levels, read indexed tide samples, and repeated the checks after Unicode-path relocation. The simulated HTTPS transport also passed range recovery, checksum retry, offline verification and removal. This is a synthetic fixture, not a regional pack or a physical Pi measurement. All four used the same manifest list. Future format changes require a fresh matrix.

## Terrain index benchmark

On a Linux amd64 development host, the C++ generator produced 29,515 ranges for all 15 masks at zoom 12. A local microbenchmark loaded four copies of the earlier per-worker ordered maps and one copy of the shared range vectors. Each process performed one million deterministic probes (MT19937 seed 1234, zoom 6–12, cycling through regions). Both returned 34,097 hits. Two alternating runs per implementation measured mean setup of 24.85 ms versus 3.88 ms, query time of 104.93 ms versus 55.03 ms, and peak process RSS of 14,646 KiB versus 7,864 KiB. This measures in-memory index operations only. Terrain source acquisition, SQLite tile decoding, rendering, contention and physical Raspberry Pi performance require separate measurements.

The [pilot run 50930068124](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/50930068124) passed native installation, recovery and rollback using 32 volumes in each of four build jobs. All four then stopped before source acquisition because the transferred compiler bundle lacked the bundled GEBCO grid. The subsequent workflow includes that grid and its bootstrap database beside the executables, and retains the terrain smoke test.
