# Measurements

Earlier 15-mask, Peru-only and five-level shoreline measurements below predate the four-tier global base. See [current terrain fixtures](support.md) for the 18 terrain masks.

## Seven European regions and six NOAA regions

[Run 51000870383](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/51000870383) used Chartplotter 187a0f41 on hosted Linux amd64. The following 16 candidates passed individual installation and verification. Brazil and Peru also passed as instruction-only manifests. The two virtual manifests add no chart payload. This is partial run evidence, separate from releases, newer Pacific bathymetry trials and physical Raspberry Pi measurements. Missing timings are marked with a dash.

| Candidate | Charts | Compressed bytes | Installed bytes | Cold prep s | Compress s | Install s | Verify s |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| noaa-east | 2601 | 2370531199 | 3585476140 | 170.28 | 26.10 | 19.57 | 8.58 |
| noaa-gulf | 1110 | 1031599186 | 1586691981 | 109.84 | 15.31 | 8.72 | 5.54 |
| noaa-lakes-rivers | 1662 | 1219497071 | 1879207106 | 119.51 | 16.16 | 9.69 | 6.19 |
| noaa-north | 1193 | 1743184184 | 2467642115 | 206.82 | 24.12 | 13.35 | 8.25 |
| noaa-pacific | 444 | 357923329 | 532760048 | 36.85 | 4.80 | 3.04 | 1.85 |
| noaa-west | 925 | 875470184 | 1291578367 | 76.63 | 10.72 | 6.58 | 3.99 |
| osea-europe-britain | 3762 | 1550266230 | 2125525033 | 87.66 | 14.12 | 10.83 | 5.16 |
| osea-europe-finland | 2984 | 1715465904 | 2333005802 | 104.56 | 16.76 | 10.23 | 5.13 |
| osea-europe-north-sea | 444 | 1584114844 | 2278793080 | 82.18 | 15.70 | 10.94 | 5.21 |
| osea-europe-norway | 3068 | 1959622198 | 2641730970 | 110.03 | 19.44 | 11.99 | 6.26 |
| osea-europe-southeast | 2497 | 1181118955 | 1590069989 | 42.16 | 9.51 | 5.99 | 2.90 |
| osea-europe-southwest | 5702 | 1525768238 | 2087544233 | 89.93 | 14.61 | 12.62 | 5.45 |
| osea-europe-straits | 1637 | 1634226942 | 2230560179 | 92.89 | 16.00 | 9.69 | 5.40 |
| osea-japan | 1633 | 851043557 | 1217856767 | 44.24 | 8.48 | 5.21 | 3.00 |
| world-3d | — | 609305259 | 956655779 | — | 5.40 | 1.89 | 1.19 |
| world-shapes | — | 1213267522 | 1293986611 | — | 4.07 | 2.66 | 1.13 |

The totals were **21,422,404,802 compressed bytes** and **30,099,084,200 installed bytes**. NOAA East used two volumes of 1,887,436,800 and 483,094,399 bytes. Europe totalled 11,150,583,311 bytes in seven single-volume packs. Norway had the smallest headroom at 40,377,802 bytes below the strict 2,000,000,000-byte ceiling.

The native coverage audit run separately over completed groups matched all 7,114 NOAA IDs across six bands and 19,281 European IDs across five. The regional totals of 7,935 and 20,094 include 821 and 813 shared references respectively. Japan matched 1,633 IDs on the earlier source snapshot. All 110 available local and installed image hash pairs matched.

[North Sea terrain](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/51000870383/job/157459283330) failed acquisition with four incomplete requests out of 49,322. The first was HTTP 429 for GEBCO tile 8/144/89. The plan contained 6,432 GEBCO, 24,024 GLO-90 and 18,866 GLO-30 requests. No terrain size is inferred from the partial download.

## Hosted runner results, 22 December 2026

[Reader 42301a92](https://github.com/bareboat-necessities/bbn-chartplotter/commit/42301a929d959cb0df28253b4a953cfe576d57b5) passed [all four hosted targets](https://github.com/bareboat-necessities/bbn-chartplotter/actions/runs/50981023652). One Linux amd64 artifact, manifest list SHA-256 `2ede4875b9fbc18244d310d75b1a0355575398a21061a2a7ad551e79a8220a6d`, reopened after relocation on Linux and Windows amd64 and arm64. Each target checked 127 synthetic vector meshes, four geographic shards, terrain, Low through Full basemap levels, 90 days of tide data, two current bins and transport recovery.

The [Japan feature-store comparison](https://github.com/bareboat-necessities/bbn-chartplotter/actions/runs/50981023720) verified 1,633 charts and 815,892 records with four writers. Two runs per setting averaged 18.513 s for four shards and 20.796 s for two on hosted Linux arm64. On hosted Linux amd64, four averaged 12.965 s and eight averaged 12.652 s. Physical Raspberry Pi measurements remain separate.

[First chart batch](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/50983450114/job/157397872471), hosted Linux amd64. These figures predate the additional per-member NOAA review scan. Acquisition is separate from local installation.

| Region | Charts | Features | Source transfer (s) | Cold preparation (s) | Download bytes | Installed bytes | Install (s) | Verify (s) | Install peak RSS (KiB) |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| NOAA East | 3,675 | 2,058,057 | 11.81 | 241.66 | 3,332,819,179 | 5,066,448,259 | 28.10 | 11.88 | 93,596 |
| OSEA Australia West | 1,908 | 160,962 | 2.10 | 11.30 | 332,926,721 | 441,227,668 | 2.04 | 0.84 | 93,908 |

Each prepared inventory matched the corresponding installed inventory. All 15 NOAA and five OSEA screenshot pairs had identical hashes. Warm preparation checks took 0.85 and 0.40 seconds respectively. The virtual Peru test installed 104 sheets in 19.08 seconds including provider acquisition, then verified the relocated 319,527,753-byte directory offline.

## Hosted Linux amd64, 21 December 2026

[Run 50972692471](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/50972692471) used reader ec5f23d. The following jobs succeeded independently. The full tides job failed. See [source review](redistribution.md) for the regional results. These measurements cover the previous generator and notice set. They are separate from physical Pi targets.

| Selection | Archive bytes | Installed bytes | Installation (s) | Verification (s) |
| --- | ---: | ---: | ---: | ---: |
| NOAA, four regions summed | 7,512,270,064 | 11,210,395,770 | 62.78 | 32.32 |
| OSEA Europe, five regions summed | 10,257,206,480 | 14,150,119,574 | 75.81 | 32.56 |
| Japan | 849,996,905 | 1,217,618,668 | 4.18 | 2.23 |
| Australia, three regions summed | 850,496,830 | 1,135,058,814 | 5.39 | 2.43 |
| World shapes | 1,213,291,713 | 1,293,986,080 | 2.47 | 1.24 |
| World 3D | 609,380,074 | 956,655,248 | 2.63 | 1.57 |

The four NOAA inventories reopened 7,114 distinct charts from 7,897 entries. All 783 shared references had consistent revisions. All 40 NOAA visual comparisons matched. NOAA distribution still requires recipient acceptance.

Europe reopened all 19,281 expected chart IDs from 19,930 regional entries. Its 649 shared references had identical revisions and all 45 comparisons matched. Together the 13 vector regions passed 115 comparisons.

Japan took 39.37 seconds for cold preparation and 7.14 seconds for compression. The installed inventory matched 1,633 upstream logical IDs. Australia's installed union matched all 3,582 IDs across five usage bands. Its 3,659 regional entries shared 77 references with identical revision hashes. Both comparisons expanded band 4 physical frames into bands 4 and 5. Across these two collections all 30 visual comparisons matched.

The direct [Brazil](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/50972692471/job/157363015542) and [Peru](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/50972692471/job/157363015494) acquisition tests took 28.86 and 12.24 seconds including network time. Relocated directories used 537,230,112 and 319,527,753 bytes respectively. Both passed offline verification. The virtual manifests distribute no images.

The [world shapes job](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/50972692471/job/157363015580) also completed the separate four-station NOAA pilot. It acquired and prepared 90 days in 7.708 seconds, installed 485,512 bytes in 0.064 seconds and reopened offline in 0.036 seconds.

## Terrain coverage and recovery

The C++ generator and Chartplotter index reader agreed on all 15 masks at zoom 12, covering 29,515 row intervals and 9,678,258 tile references including parents and edge support. This offline comparison checked range endpoints, SHA-256, zoom and tile counts. Generating the corresponding full-resolution heights and comparing the seams across regions are separate checks.

A local Linux amd64 test of the Peru mask used bundled GEBCO and 2,454 tiles through zoom 12. Installation of 12 deliberately small volumes took 0.101 s, relocation and verification 0.091 s, and decoding 0.119 s. The installer rejected changes to the maximum zoom, the index hash and one zoom's tile count. The prior revision passed verification after each rejected update. With all 15 test regions installed through zoom 7, the 3,418 shared sample references agreed. This fixture omits online regional inputs and does not measure microSD performance.

## Regional source planning

A local offline C++ planning run over all 15 regional masks at acquisition zoom 7 counted 9,231 input windows. Provider limits expanded those windows to 641,487 selections. The previous loop invoked a viewer process per selection. The batched exporter uses one process per region and retained 6,004,607 distinct provider-tile keys from 14,605,618 references. Deduplication operates within each pack. This measures selection work only. Provider caches, substitutions and additional metadata requests affect actual traffic. The largest plan, NOAA West North, still contains 1,233,546 keys and needs a full runner measurement.

## Four-shard comparison

[Chartplotter b3a15ec](https://github.com/bareboat-necessities/bbn-chartplotter/actions/runs/50963799929) replayed 815,892 records from 1,633 Japan cells with four parallel workers. Each layout ran twice, in reverse order on the second pass. Times are wall seconds for indexing. The nearby query timings are from the accompanying application benchmark on those hosted machines.

| Hosted Linux runner | Prior shard count | Prior runs (s) | Four-shard runs (s) | Nearby median / p95 (ms) |
| --- | ---: | --- | --- | --- |
| arm64 | 2 | 20.9597, 21.3787 | 18.9321, 18.8965 | 28.02 / 34.03 |
| amd64 | 8 | 12.4573, 12.3076 | 12.9251, 12.9150 | 23.13 / 30.44 |

Four shards reduced mean replay time by 10.7% on arm64 and increased it by 4.3% on amd64. These are short hosted comparisons. The arm64 machine was not a Raspberry Pi.

## Additional hosted results at 4122eaf

[NOAA Lakes and Rivers](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/50960799025/job/157327264168) verified 1,662 charts and 772,198 features with ten matching visual comparisons. Cold preparation took 109.67 s, compression 15.94 s, installation 9.56 s and verification 6.09 s. The download contained 1,219,833,231 bytes and installed to 1,879,224,921 bytes.

[NOAA Pacific](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/50960799025/job/157327264140) verified 444 charts and 204,540 features with five matching comparisons. Cold preparation took 22.72 s and installation 2.23 s for 357,719,504 compressed bytes and 532,736,903 installed bytes.

[OSEA Southeast Europe](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/50960799025/job/157327264246) verified 2,222 charts and 787,343 features with ten matching comparisons. Cold preparation took 38.71 s and installation 5.05 s for 1,131,768,336 compressed bytes and 1,533,215,990 installed bytes.

[Peru raster](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/50960799025/job/157327264264) acquired and installed 104 charts in 21.48 s on hosted Linux amd64. The relocated directory occupied 319,527,753 bytes. Offline verification and removal passed. Provider acquisition is included in that timing.

[Brazil raster](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/50960799025/job/157327264139) acquired and installed 550 indexed charts in 25.99 s. The relocated directory measured 537,230,083 bytes including registry overhead. Offline verification and removal passed. The virtual manifest contained no chart images.

## NOAA East in the all-pack run at 4122eaf

[Hosted Linux amd64 job](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/50960799025/job/157327264160) used Chartplotter 02d70b6. The [report](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/50960799025/artifacts/17507243257) records 3,675 charts in six usage bands, 2,058,057 features and 25,500 files. The NOAA partition assigned all 7,114 eligible cells with 783 shared references. The East prepared and installed inventories had the same SHA-256, `4a7355f773665b660b96fe40251cced51e6e00d498fc56d9d0058ade43769666`. All 15 rendered comparisons matched at Chesapeake, New York Harbor and Liberty in day, dusk, night, rotated and tilted views.

| Measurement | Result |
| --- | ---: |
| Selected source bytes | 378,147,507 |
| Source acquisition | 6.69 s |
| Cold preparation | 241.80 s |
| Warm preparation | 0.87 s |
| Compression | 38.11 s |
| Volume bytes | 1,887,436,800 + 1,443,100,895 |
| Installed bytes | 5,066,679,066 |
| Local installation | 29.40 s |
| Installer maximum RSS | 93,852 KiB |
| Verification | 14.09 s |

The job retained reports only. This build predates the NOAA acceptance changes and cannot be promoted as the reviewed revision. These measurements do not establish Raspberry Pi performance.

## Parallel pilot at 2a7da4c

[Hosted Linux amd64 run 50953152223](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/50953152223) used Chartplotter 2215743. All 16 jobs passed. The compiler started at 02:21:31 UTC and the installed coverage audit finished at 02:35:45 UTC on 22 December 2026, a span of 14 min 14 s. The [audit](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/50953152223/job/157304518327) matched all 31,610 eligible charts after deduplication. These measurements describe temporary CI packs. The publication job was skipped.

| Pack | Compressed bytes | Installed bytes | Cold prepare s | Compress s | Install s | Verify s | Warm prepare s |
|---|---:|---:|---:|---:|---:|---:|---:|
| noaa-east | 3331301268 | 5067288765 | 296.94 | 41.76 | 32.27 | 15.5 | 1.14 |
| noaa-lakes-rivers | 1219503009 | 1879187452 | 139.5 | 19.55 | 11.55 | 7.29 | 0.78 |
| noaa-pacific | 357806076 | 532777258 | 29.99 | 4.13 | 2.89 | 1.73 | 0.28 |
| noaa-west-north | 2601482054 | 3731020803 | 178.5 | 23.48 | 18.2 | 7.97 | 0.53 |
| osea-africa-mideast | 140275473 | 164049070 | 6.72 | 0.98 | 0.81 | 0.35 | 1.04 |
| osea-australia-east | 481401647 | 649837696 | 26.38 | 4.10 | 2.91 | 1.51 | 0.45 |
| osea-australia-other | 36047103 | 43970099 | 6.17 | 0.24 | 0.34 | 0.12 | 0.17 |
| osea-australia-west | 332954805 | 441254108 | 15.79 | 3.12 | 2.14 | 1.03 | 0.54 |
| osea-europe-north | 4589020532 | 6284371926 | 188.72 | 30.67 | 31.76 | 11.11 | 1.66 |
| osea-europe-northwest | 2864906983 | 4080113487 | 143.59 | 27.24 | 21.41 | 9.04 | 1.6 |
| osea-europe-southeast | 1132030431 | 1534173849 | 47.84 | 7.28 | 5.53 | 2.76 | 0.85 |
| osea-europe-southwest | 1524446809 | 2088078577 | 91.5 | 17.19 | 11.74 | 6.39 | 2.36 |
| osea-japan | 850486704 | 1217559623 | 36.71 | 6.92 | 4.27 | 2.61 | 0.36 |
| world-shapes | 1214408021 | 1295020667 | — | 3.54 | 2.45 | 1.25 | — |

The 13 vector packs and world shapes total 20,676,070,915 compressed bytes and 29,008,703,380 installed bytes. Regional totals include duplicated boundary charts. Timed phases exclude network transfer. Blank preparation times indicate that the job did not time that phase separately. The raster jobs fetched from the original providers. Brazil took 24.37 s for acquisition and installation and used 537,230,110 bytes after relocation. Peru took 12.33 s and used 319,527,753 bytes. Neither raster manifest carried chart volumes.

A [separate reader run](https://github.com/bareboat-necessities/bbn-chartplotter/actions/runs/50956496165) at ddba2cf passed on hosted Linux amd64, Linux arm64, Windows amd64 and Windows arm64 using the same synthetic reference artifact. Physical Raspberry Pi 4 and 5 results remain outstanding.

## Parallel regional pilot at 917fb10

[Hosted Linux amd64 run 50950280497](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/50950280497) passed 16 of 16 pilots and 115 screenshot comparisons. The final installed identity audit found 7,114 NOAA, 19,281 European, 3,582 Australian and 1,633 Japanese charts. Fourteen regional jobs overlapped. The measured interval from compiler start through audit completion was 14 min 46 s (02:03:22–02:18:08 UTC on 22 December 2026). The preceding three-job run took 28 min 46 s through the last regional job, with one early NOAA failure and no final audit. Runner availability and different test outcomes limit this comparison.

The compiler job took 7 min 29 s, including 6 min 17 s from the CMake build command to final linking. This run predates compiler bundle caching. It provides a cold baseline only.

## Regional validation at 929d785

[Run 50945331997](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/50945331997) used Chartplotter 2215743 on hosted Linux amd64. All nine OSEA packs passed, including the previously failing Helsinki and Adriatic views and the new Melilla, Fremantle and Cocos Islands cases. All 75 OSEA comparisons and 30 NOAA comparisons matched exactly. These views used the existing portrayal catalogue and disabled relief and basemap. Neither physical Raspberry Pi performance nor full terrain rendering was measured here.

| Region | Chart references | Features | Compressed bytes | Installed bytes | Cold prep (s) | Install (s) | Verify (s) | Installer KiB | PNG matches |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| [noaa-east](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/50945331997/job/157274473301) | 3675 | 2058057 | 3331282422 | 5067174077 | 306.99 | 28.77 | 14.93 | 93864 | 15 |
| [noaa-pacific](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/50945331997/job/157274473302) | 444 | 204540 | 357797515 | 532756778 | 24.48 | 2.28 | 1.47 | 93960 | 5 |
| [noaa-west-north](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/50945331997/job/157274473295) | 2116 | 1407336 | 2601548704 | 3730910211 | 185.29 | 19.17 | 9.42 | 93584 | 10 |
| [osea-africa-mideast](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/50945331997/job/157274473390) | 295 | 14536 | 140257728 | 164061358 | 6.63 | 0.55 | 0.26 | 94436 | 5 |
| [osea-australia-east](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/50945331997/job/157274473582) | 1490 | 325652 | 481155437 | 649448576 | 22.38 | 2.80 | 1.45 | 93480 | 10 |
| [osea-australia-other](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/50945331997/job/157274475957) | 261 | 5702 | 36047284 | 43966003 | 4.77 | 0.42 | 0.17 | 94096 | 5 |
| [osea-australia-west](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/50945331997/job/157274475811) | 1908 | 160962 | 332906273 | 441286876 | 16.31 | 2.52 | 1.00 | 94268 | 5 |
| [osea-europe-north](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/50945331997/job/157274473487) | 7527 | 3185803 | 4585194684 | 6285068246 | 244.98 | 33.33 | 12.75 | 94008 | 20 |
| [osea-europe-northwest](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/50945331997/job/157274473447) | 4184 | 2425229 | 2871102910 | 4081440591 | 167.19 | 18.90 | 10.72 | 93932 | 5 |
| [osea-europe-southeast](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/50945331997/job/157274473365) | 2222 | 787343 | 1132036937 | 1534079641 | 60.09 | 7.00 | 3.74 | 94588 | 10 |
| [osea-europe-southwest](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/50945331997/job/157274473425) | 5702 | 1211639 | 1524129971 | 2087484657 | 62.54 | 9.51 | 4.55 | 93888 | 5 |
| [osea-japan](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/50945331997/job/157274473314) | 1633 | 815892 | 851045333 | 1217825863 | 36.99 | 4.17 | 2.30 | 93876 | 10 |

The 5 European regions total 10,252,722,230 compressed bytes, 14,152,134,493 installed bytes and 69.29 seconds for sequential installations. All 9 OSEA jobs together total 11,953,876,557 compressed bytes, 16,504,661,811 installed bytes and 79.20 seconds of summed install time, excluding downloads. The source plans reported zero unassigned cells. Their 25,222 regional references comprise 24,496 distinct OSEA identities plus 649 additional European and 77 additional Australian references. An independent C++ comparison of the nine downloaded `prepared.json` reports against the exact catalogue digests confirmed all 1,633 Japanese, 3,582 Australian and 19,281 European identities, including correct regional assignment. Each job compared its installed fingerprints to prepared ones locally. The new audit step will also compare the downloaded installation reports together.

[NOAA Lakes and Rivers](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/50945331997/job/157274473359) stopped before compilation when the ISO catalogue returned HTTP 404. Three other NOAA regions passed with the same source digest. Do not combine the previous run's Lakes and Rivers data with this run to claim a complete USA result.

[Brazil](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/50945331997/job/157274473255) peaked at 93,616 KiB and occupied 537,230,043 bytes after relocation. The earlier values were 204,840 KiB and 784,967,160 bytes. [Peru](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/50945331997/job/157274473319) peaked at 94,208 KiB and occupied 319,527,753 bytes. Direct acquisition and installation took 25.94 and 6.92 seconds respectively. Both passed offline verification and removal.

[World shapes](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/50945331997/job/157274475939) measured 1214408011 bytes compressed and 1295020667 bytes installed. Installation took 2.23 seconds and verification took 1.07 seconds.

## Expanded pilot at 26d65d3

[Run 50938392607](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/50938392607) used hosted Linux amd64 with Chartplotter 2a2b353. Times are wall seconds. The vector install excludes downloading and uses an existing symbol catalogue. RSS is the installer process peak. These are CI measurements, with no physical Pi results.

| Region | Charts | Features | Compressed bytes | Installed bytes | Cold prep | Install | Verify | RSS KiB |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| [Japan](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/50938392607/job/157256433098) | 1,633 | 815,892 | 850,884,421 | 1,217,444,935 | 43.53 | 5.11 | 2.95 | 93,692 |
| [NOAA East](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/50938392607/job/157256433189) | 3,675 | 2,058,057 | 3,331,695,737 | 5,066,875,069 | 236.01 | 28.42 | 12.04 | 94,120 |
| [NOAA Lakes and Rivers](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/50938392607/job/157256433036) | 1,662 | 772,198 | 1,219,487,617 | 1,879,244,796 | 88.16 | 7.95 | 4.70 | 93,680 |
| [NOAA West and North](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/50938392607/job/157256433045) | 2,116 | 1,407,336 | 2,600,847,844 | 3,731,037,187 | 185.21 | 19.09 | 9.35 | 93,944 |
| [NOAA Pacific](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/50938392607/job/157256433000) | 444 | 204,540 | 357,835,939 | 532,769,066 | 32.84 | 2.60 | 1.59 | 93,972 |
| [osea-europe-northwest](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/50938392607/job/157256433173) | 4184 | 2425229 | 2871219732 | 4081346383 | 107.43 | 18.36 | 6.70 | 93504 |
| [osea-europe-southwest](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/50938392607/job/157256433266) | 5702 | 1211639 | 1524533270 | 2087464177 | 90.10 | 11.63 | 6.43 | 93468 |
| [osea-australia-east](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/50938392607/job/157256433251) | 1490 | 325652 | 481162093 | 649489536 | 22.04 | 2.83 | 1.45 | 94008 |

The four NOAA jobs verified 7,897 regional references. A separate native coverage run on catalogue SHA-256 `9169c111a16bd0219dc2414a193280cec0bc4f10f6f01d459822ce9d9e3913b8` gave matching region counts, 7,114 unique cells in bands 1 through 6, and 783 additional references across boundaries.

[World shapes](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/50938392607/job/157256435918) passed all five basemap level checks. The compressed payload measured 1,214,408,014 bytes and expanded to 1,295,020,667 bytes. Installation took 2.47 s with 59,176 KiB peak RSS. Separate verification took 1.24 s.

Northern Europe and Southeast Europe installed but failed PNG comparisons at Helsinki and in the Adriatic respectively. Africa and the Middle East, Western Australia and Australia's surrounding islands lacked comparison locations. The revised suite includes Melilla, Fremantle and the Cocos Islands. Every vector ID now requires at least one location. The fixes need a new hosted pilot.

[Peru](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/50938392607/job/157256433067) acquired 104 sheets in 13.65 s, using 94,288 KiB peak RSS and 319,527,753 bytes after relocation. [Brazil](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/50938392607/job/157256433064) acquired 550 indexed charts in 25.49 s, using 204,840 KiB peak RSS and 784,967,160 bytes including the snapshot. Both times include provider download and one-time preparation. Both passed offline verification and removal. Brazil exceeded the 128 MiB memory target.

[Four-worker comparison](https://github.com/bareboat-necessities/bbn-chartplotter/actions/runs/50938055804) verified 815,892 records in each pass over Japan. Two alternating runs per configuration averaged 13.96 s with four shards versus 13.79 s with eight on hosted amd64. On hosted arm64, four averaged 18.64 s versus 20.92 s with two. The small amd64 difference needs more trials before drawing conclusions.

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

## First two chart batches on 22 December

[Hosted Linux amd64 run 51000870383](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/51000870383) used generator `187a0f41`. These are CI measurements. No physical Raspberry Pi or public release was involved. Installation excludes network transfers. The table includes the verified candidates from [batch 1](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/51000870383/job/157459283282) and [batch 2](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/51000870383/job/157459283303).

| Pack | Compressed bytes | Installed bytes | Install s | Verify s |
|---|---:|---:|---:|---:|
| noaa-east | 2370531199 | 3585476140 | 19.57 | 8.58 |
| noaa-north | 1743184184 | 2467642115 | 13.35 | 8.25 |
| osea-europe-finland | 1715465904 | 2333005802 | 10.23 | 5.13 |
| osea-europe-norway | 1959622198 | 2641730970 | 11.99 | 6.26 |
| osea-europe-southeast | 1181118955 | 1590069989 | 5.99 | 2.90 |
| osea-europe-straits | 1634226942 | 2230560179 | 9.69 | 5.40 |
| world-3d | 609305259 | 956655779 | 1.89 | 1.19 |
| world-shapes | 1213267522 | 1293986611 | 2.66 | 1.13 |

The six successful vector cases had identical prepared and installed inventory reports and 60 matching visual comparison hashes. The regional counts include shared charts. The world relief index held 349,525 tiles through zoom 9. Both world packs used Low, Medium, High and Full.

Australia East failed during cache discovery after its upstream catalogue gained modeled depth companions. The forecast batch failed on Malakal Harbor (1841275). The six-station NOAA and CHS pilot in batch 1 passed separately. The full forecast export remains necessary.

### Third chart batch

[Batch 3](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/51000870383/job/157459283293) used the same 187a0f41 compiler. The following four vector packs passed installation and offline verification. Their installed inventories matched the prepared inventories. Across the first three batches all 90 local and installed image pairs had equal hashes.

| Pack | Charts | Compressed bytes | Installed bytes | Cold preparation s | Install s | Verify s |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| noaa-lakes-rivers | 1662 | 1219497071 | 1879207106 | 119.51 | 9.69 | 6.19 |
| noaa-west | 925 | 875470184 | 1291578367 | 76.63 | 6.58 | 3.99 |
| osea-europe-southwest | 5702 | 1525768238 | 2087544233 | 89.93 | 12.62 | 5.45 |
| osea-japan | 1633 | 851043557 | 1217856767 | 44.24 | 5.21 | 3.00 |

Brazil acquired and installed directly from the provider in 32.74 seconds and occupied 537230096 bytes including the registry. Australia Other failed with the same incompatible reader as Australia East.

### Regional terrain acquisition

Offline planning on Linux amd64 used the compiler from [run 51000870383](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/51000870383) with the complete zoom 12 region masks and the exporter's zoom 7 windows. Counts cover all levels, with parents and adjacent boundary tiles. The 5,037,506 planned source requests are deduplicated within each pack by provider and tile key. They measure work before any network activity. Cached tiles, unavailable coverage and providers that use several HTTP requests per tile affect actual network transfers.

| Region | Output tiles | Planned source requests |
| --- | ---: | ---: |
| noaa-east-3d | 237050 | 185187 |
| noaa-gulf-3d | 65622 | 73988 |
| noaa-lakes-rivers-3d | 155712 | 164897 |
| noaa-west-3d | 171332 | 140426 |
| noaa-north-3d | 2187602 | 1135163 |
| noaa-pacific-3d | 823450 | 553079 |
| osea-europe-norway-3d | 503530 | 326941 |
| osea-europe-straits-3d | 85991 | 109219 |
| osea-europe-finland-3d | 488653 | 325849 |
| osea-europe-britain-3d | 196254 | 151004 |
| osea-europe-north-sea-3d | 34233 | 49322 |
| osea-europe-southwest-3d | 269880 | 206962 |
| osea-europe-southeast-3d | 721051 | 474692 |
| osea-australia-east-3d | 106087 | 87240 |
| osea-australia-west-3d | 147048 | 118054 |
| osea-australia-other-3d | 993670 | 637790 |
| osea-japan-3d | 475542 | 297693 |

The counts guide job ordering only. Neither the planner's source selection nor the packaged detail levels change with scheduling.

### Additional measurements from run 51000870383

The independent union audit of the [four chart batches](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/51000870383) found 19,281 of 19,281 unique European IDs across 20,094 regional references, and 7,114 of 7,114 NOAA IDs across 7,935 references. The seven European vector downloads totalled 11,150,583,311 bytes. The largest was Norway at 1,959,622,198 bytes. All seven volume sums matched their manifests and were strictly below 2,000,000,000 bytes. These results apply to the pilot using 187a0f41.

The following older-generator terrain attempts reached complete chart preparation including neighboring vectors. They failed regional acquisition. Times cover the indicated phase only. Neither produced a verified terrain volume.

| Attempt | Input charts | Features | Source bytes | Cold preparation s | Regional requests | Incomplete | Elapsed from plan to error |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| [Southwest Europe](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/51000870383/job/157459283240) | 11,961 | 4,284,510 | 580,834,013 | 302.18 | 206,962 | 82 | 2 h 55 m 35 s |
| [Gulf](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/51000870383/job/157459283488) | 4,813 | 2,461,728 | 452,900,310 | 469.32 | 73,988 | 60 | 1 h 09 m 36 s |

Southwest Europe's first failure was the GLO-30 crop 11/927/845. A local GDAL replay of [the source granule](https://copernicus-dem-30m.s3.amazonaws.com/Copernicus_DSM_COG_10_N30_00_W017_00_DEM/Copernicus_DSM_COG_10_N30_00_W017_00_DEM.tif) (SHA-256 `2073fb1eb794b2fded2552ec0d4fa54f14ac795acf1ea59bfb6ec4a3de093e03`) reproduced a valid Float32 crop with 0% valid samples. Its northern edge at 30.000138° falls just south of the granule's southern edge. The Gulf's first failure was a GEBCO HTTP 429. The logs identify only the first failure in each set. Do not assume one fix covers all requests. Australia East and NOAA Pacific then failed while looking up the same overlapping Australian OSEA cell on the old reader.

### NOAA terrain job limits in run 51000870383

Three earlier generator jobs hit the 350-minute job limit. The final progress counter includes failed requests and is printed only every 256 attempts. The fractions below are the last observed counters. None of the three jobs produced a verified volume or a final report artifact.

| Region and log | Planned GEBCO / CRM / GLO-90 / GLO-30 requests | Last recorded counter | Time from plan to last counter | Next pack in batch |
| --- | --- | ---: | ---: | --- |
| [East](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/51000870383/job/157459283253) | 23,257 / 5,284 / 86,549 / 70,097 | 181,248 / 185,187 | 5 h 30 m 35 s | Australia Other did not start |
| [North](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/51000870383/job/157459283262) | 150,651 / 100 / 527,277 / 457,135 | 1,061,888 / 1,135,163 | 5 h 38 m 21 s | Australia West did not start |
| [Lakes and Rivers](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/51000870383/job/157459283407) | 20,600 / 7,125 / 75,874 / 61,298 | 159,488 / 164,897 | 5 h 04 m 32 s | Finland did not start |

East logged a NOAA CRM HTTP 500 at 9/162/230, an unexpected DAP2 schema or crop size at 10/311/388 and a slow transfer at 10/320/378. North logged a GEBCO HTTP 429 at 10/55/331. Lakes and Rivers reduced 406,557 requests in 17,728 windows to 164,897 unique inputs. Its final counter logged a slow NOAA CRM transfer at 10/318/390. The job timed out 29 min 54 s later. Failed transfers cannot establish absence of coverage. Preserve the requested windows and validate each source before composing terrain.

[Terrain batch 9](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/51000870383/job/157459283431) started after Europe changed. Its report ZIP matched SHA-256 `9d80f5201b88198e789feec29f09e5866a9b0229e387f8b591dd6388f87ca23b`. Britain and its neighboring coverage selected 14,034 of 19,283 European IDs across all five bands. The old reader reported missing cached cell `b1_-150000000_150000000` after 0.85 s of cold preparation. See the [catalogue compatibility check](results/europe-74.md) and [new reader trials](results/europe-960.md). No terrain was verified.

### Norway and Southeast Europe terrain in run 51000870383

[Batch 7](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/51000870383/job/157459283311) used the old reader and masks. Its downloaded report ZIP matched GitHub SHA-256 `ff8667fbe68db3719dd64c5b16fe79adeb3a3e89ac9f4010cb89ce97d0a8841a`. Neither attempt produced a verified terrain volume.

* Norway prepared 8,622 input charts including neighbors, 4,599,605 features and 595,295,101 source bytes. Cold preparation took 300.82 s and warm reopening took 2.55 s. The planner reduced 809,146 requests in 36,392 windows to 326,941 unique inputs (42,437 GEBCO, 156,007 GLO-90 and 128,497 GLO-30). After 4 h 27 m 57 s from planning, 366 remained incomplete. GEBCO failures included HTTP 429 at 8/140/58, TLS EOF at 10/574/261 and HTTP 503 at 10/577/202. The final counter counted attempts including failures.
* Southeast started on a different European catalogue during the same job. It selected 12,910 of 19,283 charts, including neighbors, across five bands. The old reader stopped on missing cached cell `b1_-150000000_150000000` after 0.60 s. This attempt used [the Dutch update](results/europe-72.md) while Norway had used the prior 19,281-chart inventory. The two inputs cannot form one release snapshot.

[Build 967 replayed six failed GEBCO windows](results/gebco-967.md) from Norway, North Sea, Gulf and North. Individual requests and grouped crops matched across 86,217 elevations and 86,217 source identifiers. All four regions still need complete terrain verification.
