# 90-day NOAA and Canadian forecast diagnostic with reader 963

On December 22, 2026 the resumed local NOAA snapshot finished with every station and bin accounted for. The [Canadian snapshot](iwls-90.md) covered the same time span. The native C++20 audit checked the separate databases against their station catalogues and again after combining them in scratch storage. The coverage window was December 22, 2026 at 00:00 UTC through March 22, 2027 at 00:00 UTC.

| Product | Station or bin IDs | Regular series | Event series | Recorded unavailable |
| --- | ---: | ---: | ---: | ---: |
| NOAA tides | 3,502 | 1,258 | 3,496 | 3 |
| NOAA currents | 4,448 | 2,281 | 4,161 | 283 |
| CHS IWLS water levels | 1,088 | 1,060 | — | 28 |

Regular and event products overlap. The NOAA series contain 16,484,832 regular tide samples and 29,890,224 regular current samples. All 2,242 subordinate tide and 1,885 subordinate current IDs had either events or an explicit denial. Malakal Harbor (1841275) had no MLLW high/low events. NOAA returned neither MLLW samples nor events for 8764311 and 9450623. The current denials comprised 178 unsupported predictions and 105 weak or variable bins. A transport error never counts as a denial. The 28 Canadian exceptions were inactive stations with confirmed empty windows and subwindows.

Three NOAA tide references (8660754, 8762483, 9751388) and four current bins (KOD0906/31, SEA0304/12, SEA0304/14, SEA0710/21) retained regular samples without supplementary event rows. The exporter previously suppressed errors while requesting supplementary events at reference stations. The [follow-up](https://github.com/bareboat-necessities/bbn-chartplotter/pull/238) validates the whole request, retries failed windows in segments and records event-only denials separately. This diagnostic grants no forecast release approval.

## Repeat checks on 22 December

The repeat export of 82 earlier unavailability records reproduced the same 82 station and bin pairs. This includes ACT1746, whose earlier HTTP error could not establish a denial. The sorted list SHA-256 was `23851c2a8fe18d0f0cfd3f333c92733e0f066af03a2a684b1aa3e2b307029abb`.

A [fresh 90-day subset export](https://github.com/bareboat-necessities/bbn-chartplotter/blob/b2f7dd54ca927b5d689bab06a603cc5179d07f84/docs/results/pack-reference-events.md) retained all 91,728 regular samples across the seven reference IDs. NOAA returned 2,722 events across all four current bins. The three tide stations received explicit MLLW event denials across the full window and each retry interval. The repeated sample files matched the originals byte for byte.

A second scratch test used these event products, matching by the external station, product, bin and unchanged sample path. It combined the results with the completed same-day NOAA and Canadian diagnostics and ran the stricter pack validator. After installation and relocation, the reader decoded 7,661 NOAA event series containing 4,105,741 events. All four end-of-window queries passed. The three reference stations with samples but no extrema are distinct from the 314 fully unavailable products.

| Revised diagnostic | Measurement |
| --- | ---: |
| Compressed bytes across three volumes | 292,536,789 |
| Installed bytes | 1,004,733,965 |
| Verify and package | 12.22 s |
| Offline installation | 5.82 s |
| Relocation, cleanup, verification and event scan | 5.83 s |
| Four offline queries | 0.100 s |

These local results use the build 963 installer with a mixed diagnostic snapshot. Run a fresh full generation on one validated commit before any release.



## Offline installation

The three pilot volumes totalled 292,556,123 compressed bytes and 1,004,694,449 installed bytes. The [build 963](reader-963.md) reader installed them offline, moved the registry to a Unicode path, removed the input volumes and verified the relocated data. The installed-only queries used an empty writable cache and made no downloads. They checked reference samples at day 89, expiration past the final sample and subordinate events at day 88.

| Query | Regular samples | Events |
| --- | ---: | ---: |
| 1612340 | 13,104 | 345 |
| 1610367 | 0 | 345 |
| ACT1616, bin 1 | 13,104 | 711 |
| ACT0091, bin 1 | 0 | 711 |

| Linux amd64 workspace operation | Seconds |
| --- | ---: |
| Check and combine completed snapshots | 7.18 |
| Validate and package | 14.67 |
| Install | 6.10 |
| Move, remove volumes and verify | 5.16 |
| Four queries including process startup | 0.081 |

The largest child RSS was 102,616 KiB. This diagnostic includes pre-exec process memory. The stage timings exclude forecast acquisition. Disk-backed local trials used a checkpointed export and a diagnostic-only combination of the two snapshots. Release generation must repeat the full native acquisition and verify the live inputs. Retain the [CHS notice](../CHS-NOTICE.txt) for the non-commercial evaluation derivative. **Not for navigation.**

## Snapshot identities

| Input | SHA-256 |
| --- | --- |
| NOAA tide stations | `8d09fc8cc9281f029ca1833b9dd5a39517efb87a8cae2dfeda577bb74f304a65` |
| NOAA current stations and bins | `670e453a1620e44375991b4444d32fdbbf054b737b54f2960532fc4e85f32576` |
| CHS IWLS stations | `5666b45c42f6219831e081946ba409f518ccf78cc927ca73e3cde59e8acc2857` |
