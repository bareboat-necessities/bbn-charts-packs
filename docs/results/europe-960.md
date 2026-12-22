# European catalogue transition, build 960

The [Trixie amd64 job](https://github.com/bareboat-necessities/bbn-chartplotter/actions/runs/51065104317/job/157671047086) built test merge `011420ba362dc3e321d2644c2f032cade2c3f827`. The Debian artifact ZIP matched GitHub's SHA-256 `6b88743fa010d375d6cd9c3351d05b04fef235b73159f81a59f4cdddd3b78568`. The extracted chartplotter executable hashed to `28ad0fa1457aa4816f6a6d478a1b085e9ca562192c7ced72d67997229f729f13`. These Linux amd64 pilots test the [enriched catalogue](europe-74.md) with the combined reader. Production approval requires independent validation of the pinned generator.

## Exact catalogue inputs

On December 22 the [upstream release inventory](europe-960-inputs.json) matched 105 geometry archives (810,788,335 bytes) and all 1,075 depth archives (29,279,695 bytes). For each of 1,180 URLs, the public release metadata matched the name, byte count, upload state and SHA-256 in the catalogue across 24 tags. Local hashes also matched. These are upstream OSEA source archives. Prepared BBN releases require separate verification.

The direct download stopped during two local trials. The [new upstream build](https://github.com/bareboat-necessities/osm-chart-tiles/actions/runs/51061193546) generated 61 archives and reused 44. The other 44 matching archives came from [an earlier upstream run](https://github.com/bareboat-necessities/osm-chart-tiles/actions/runs/50909103699). The offline harness verifies each archive against the current catalogue before compilation. Exclude local copies from download timing.

## Reasons for repartitioning

On the initial Norway mask the native writer produced 2,087,170,170 compressed bytes for 3,068 charts and 1,442,100 features. The two verified volumes measured 1,887,436,800 and 199,733,370 bytes. The manifest declared 2,898,575,748 installed bytes. The local trial was killed during installation and the measured total exceeded the limit by 87,170,170 bytes. This candidate failed.

Moving Skagerrak to Straits freed space in Norway. Two boundary trials exposed new preprocessing near Stavanger in the local reference. The day view needed `b4_60000000_587500000` and `b4_60000000_590000000`. Rotation also required `b4_62500000_590000000`. Keep these approaches together in Norway and retain the unchanged camera comparisons. The native footprint planner checks the full set of chart IDs, revisions, depth attachments and bands before and after moving the boundary.

## Successful local round trips

| Selection | IDs | Features | Compressed bytes | Installed bytes | Cold s | Warm s | Install s | Verify s | Matching frames |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| Finland | 2,984 | 1,120,307 | 1,828,673,775 | 2,531,487,040 | 197.88 | 2.17 | 12.24 | 6.21 | 10/10 |
| Straits | 1,661 | 1,253,439 | 1,758,595,456 | 2,419,885,760 | 177.01 | 2.08 | 13.82 | 7.34 | 5/5 |

Straits took 56.68 s for acquisition and 20.88 s for compression. All seven volume hashes, Copenhagen image pairs and 1,661 installed IDs matched. The installed inventory SHA-256 was `c7049f4373abe02c9c52eaea01b8a1b124d4894e796621b9f1121fe26f0a9524`. The isolated installer peaked at 69,576 KiB and verification peaked at 35,060 KiB. There were no warm decode or mesh calls.

Storage was RAM-backed. The same level 9 writer used a 256 MiB volume cap. The harness reclaimed consumed scratch files and checked the compressed volumes before installation. Compression timings include a second SHA-256 pass. Finland took 32.85 s for acquisition and 21.03 s for compression. The warm run recorded zero decode and mesh calls. The prepared and installed ID maps matched byte for byte with digest `66a5255955097e8e2dd67f9478aa7e2605266ac9471286cbba31bc305ab46819`. Peak child RSS during installation was 171,288 KiB including the parent before exec. The parent footprint prevents using this number to determine the installer's memory requirement.

## Norway and Skagerrak boundary trial

The third mask retained the Stavanger approaches. All 3,033 prepared and installed IDs matched (SHA-256 `2e56fd62189196af69da719f43aec4732d49c221ddccadb013e4b276607722d1`). Both locations passed all five frame comparisons, including rotation and tilt. The warm run had zero decode, mesh and feature-commit calls. All eight volume hashes passed. Their **2,003,262,579 bytes** still exceeded the regional limit by 3,262,579 bytes, so the generator rejected this candidate. The installed size was 2,784,999,504 bytes for 1,378,027 features.

| Download s | Cold s | Warm s | Compress s | Install s | Verify s |
|---:|---:|---:|---:|---:|---:|
| 41.23 | 216.11 | 2.55 | 23.77 | 14.76 | 7.50 |

A separate small launcher isolated the two reader processes. They peaked at 69,568 and 35,208 KiB respectively. Linux reported 175,264 KiB for both when measured directly from the generator. A control experiment spawning `/bin/true` from a process with 180 MiB of resident test data reproduced this artifact. The direct measurement was 185,728 KiB. Starting the same command through a clean native measurement process reported 9,044 KiB. Keep earlier combined peaks separate from measurements of reader working memory. All these observations used Linux amd64 and RAM-backed storage.

The next footprint trial groups the Faroes and Shetland with Britain. Native planning retains all 19,283 IDs, their revisions, attachments, footprints and bands across 20,103 regional references. Norway selects 2,873 and Britain selects 3,942. The other five selections are unchanged from the third mask. Planning alone cannot establish that these selections pass the size or rendering checks.

## Fourth Norway boundary

The move to Britain brought Norway to 1,963,352,975 bytes, with 36,647,025 bytes to spare. Both volumes passed SHA-256 verification. The 2,873 installed IDs matched the expected and prepared inventories with 1,341,532 features and 2,723,105,306 installed bytes. The prepared and installed ID files both hashed to `9f25d0546dc9b15c06ecb3332dd0626bb5bd0cb2b2b76045252a219ee2d0df2f`. Both locations passed all ten PNG comparisons. Warm profiles reported no decoding or mesh preparation.

| Cold s | Warm s | Compress s | Install s | Verify s | Install peak KiB | Verify peak KiB |
| ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| 257.37 | 3.55 | 29.67 | 19.37 | 11.94 | 69,544 | 34,936 |

This trial used disk-backed Linux amd64 workspace storage, verified cached source archives and an independent measurement process. The production volume limit yielded parts of 1,887,436,800 and 75,916,175 bytes.

Britain including the Faroes and Shetland also passed. The single verified volume measured 1,614,724,695 bytes for 2,205,269,693 installed bytes. The 3,942 chart IDs matched the native plan, prepared and installed lists, with 1,174,080 features. The two lists hashed to `80dc2e8e2d0c9e4b661993bb92169b34ca6b191461c16e486637f288eaa17c22`. All five PNG pairs matched. Warm decoding and mesh preparation stayed at zero. On the same disk-backed system, cold preparation took 74.59 s, warm preparation 2.59 s, compression 21.20 s, installation 27.81 s and verification 11.55 s. Installation peaked at 69,580 KiB and verification at 36,072 KiB. Other pilots were using this disk concurrently.

## Seven-region size check

The fourth mask passed the strict 2,000,000,000-byte limit in each region. The [20 volume records](europe-960-sizes.json) total 11,654,432,658 compressed bytes and 16,131,931,939 installed bytes. The largest region has 36,647,025 bytes of headroom. Keep checking every new upstream revision.

| Region | Charts | Compressed bytes | Installed bytes | Cold s | Warm s | Install s | Verify s | Matched PNGs |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| Norway | 2,873 | 1,963,352,975 | 2,723,105,306 | 257.37 | 3.55 | 19.37 | 11.94 | 10 |
| Straits | 1,661 | 1,758,595,456 | 2,419,885,760 | 177.01 | 2.08 | 13.82 | 7.34 | 5 |
| Britain | 3,942 | 1,614,724,695 | 2,205,269,693 | 74.59 | 2.59 | 27.81 | 11.55 | 5 |
| Finland | 2,984 | 1,828,673,775 | 2,531,487,040 | 197.88 | 2.17 | 12.24 | 6.21 | 10 |
| North Sea | 444 | 1,602,181,156 | 2,292,782,313 | 64.96 | 1.69 | 14.77 | 8.17 | 5 |
| Southwest | 5,702 | 1,589,548,212 | 2,177,572,933 | 98.87 | 3.12 | 16.19 | 12.05 | 5 |
| Southeast | 2,497 | 1,297,356,389 | 1,781,828,894 | 111.79 | 4.07 | 13.80 | 12.74 | 15 |

The installed lists contained 20,103 references to 19,283 unique charts, with all 820 additional references agreeing on revisions. The union matched the entire current upstream inventory. The native planner rechecked the expected chart records, including source revisions, attachments, footprints and bands. Its output matched the fourth plan byte for byte (SHA-256 `383523d125f9f1d5d3b3a6b532db04bde912d2fc9ac6bbd23280f61a463aa75d`). All [55 image comparisons](europe-960-visual.json) matched. All warm profiles showed zero decode and mesh calls.

Finland and Straits used RAM-backed storage and 256 MiB volumes before the final Norway and Britain change. Their regional masks and selected inputs matched the final plan. The other five trials used disk-backed storage and 1,800 MiB volumes. This combined diagnostic checks sizes and coverage. Release validation must repeat the full collection under one generator and the same complete regional plan.
