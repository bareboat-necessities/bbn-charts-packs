# European catalogue transition, build 960

The [Trixie amd64 job](https://github.com/bareboat-necessities/bbn-chartplotter/actions/runs/51065104317/job/157671047086) built test merge `011420ba362dc3e321d2644c2f032cade2c3f827`. The Debian artifact ZIP matched GitHub's SHA-256 `6b88743fa010d375d6cd9c3351d05b04fef235b73159f81a59f4cdddd3b78568`. The extracted chartplotter executable hashed to `28ad0fa1457aa4816f6a6d478a1b085e9ca562192c7ced72d67997229f729f13`. These Linux amd64 pilots test the [enriched catalogue](europe-74.md) with the combined reader. Production approval requires independent validation of the pinned generator.

## Reasons for repartitioning

On the initial Norway mask the native writer produced 2,087,170,170 compressed bytes for 3,068 charts and 1,442,100 features. The two verified volumes measured 1,887,436,800 and 199,733,370 bytes. The manifest declared 2,898,575,748 installed bytes. The local trial was killed during installation and the measured total exceeded the limit by 87,170,170 bytes. This candidate failed.

Moving Skagerrak to Straits freed space in Norway. Two boundary trials exposed new preprocessing near Stavanger in the local reference. The day view needed `b4_60000000_587500000` and `b4_60000000_590000000`. Rotation also required `b4_62500000_590000000`. Keep these approaches together in Norway and retain the unchanged camera comparisons. The native footprint planner checks the full set of chart IDs, revisions, depth attachments and bands before and after moving the boundary.

## Successful local round trips

| Selection | IDs | Features | Compressed bytes | Installed bytes | Cold s | Warm s | Install s | Verify s | Matching frames |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| Finland | 2,984 | 1,120,307 | 1,828,673,775 | 2,531,487,040 | 197.88 | 2.17 | 12.24 | 6.21 | 10/10 |

Storage was RAM-backed. The same level 9 writer used a 256 MiB volume cap. The harness reclaimed consumed scratch files and checked the compressed volumes before installation. Compression timings include a second SHA-256 pass. Finland took 32.85 s for acquisition and 21.03 s for compression. The warm run recorded zero decode and mesh calls. The prepared and installed ID maps matched byte for byte with digest `66a5255955097e8e2dd67f9478aa7e2605266ac9471286cbba31bc305ab46819`. Peak child RSS during installation was 171,288 KiB including the parent before exec. This exceeds the working memory target and needs separate process profiling.
