# Chart input and installation review, 25 December 2026

All packs on this page come from [run 51850110771](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/51850110771) and use the pinned generator `7c40052dd95924d8c87b074a52e1906b511ddac7`. The OSEA packs are the first ones built from the version 7 tiles. The figures come from the job logs of that run. The report archives were not downloaded for this review.

The native union audit compared 33,320 regional references with 31,612 distinct chart IDs. The installed counts match all four upstream inventories and shared revisions agree. See the [audit](chart-union-1131.json) for the regional assignments. All counts equal those of the [previous review](chart-union-1038.md).

Every input checksum below was calculated again outside the workflow from the repository files and the public catalogues. The first 12 digits of all 23 match the revisions that the run printed. The three OSEA catalogues and both NOAA lists were downloaded for this. For the Peruvian provider pages and the harmonic archive, the calculation used the digests recorded in the previous review.

| Source | Catalogue SHA-256 |
| --- | --- |
| NOAA ENC footprints | `89a33c64bb4229b3145a5cf5a4136a9f0e23dc80410c3f11baf5b7fd997af3a7` |
| NOAA ENC active list | `1bd0177a2e28921d292d3a02b68fa83cf1242419647402f23113f044ed2b15f8` |
| OSEA Japan | `1cfee870040d0f58b7533baaeb3fc2b3d914ac6549df0e2d716b8695b51097e6` |
| OSEA Australia | `ebfdf300d9092868b4016ff88fe6341cb550fb1b4e8d20c22b530a83ca49671b` |
| OSEA Europe | `fd2f3316289b453532aa65950899e04eba63df82e77f4b01a5df5da85b0a9490` |

Byte counts can vary between builds. The logs record 140 local and installed image pairs, and all of them match. Each European region totals less than 2,000,000,000 compressed bytes across all volumes. The [size check](regional-terrain-staging.md#european-aggregate-size-check) explains the borders.

| ID | References | Download bytes | Installed bytes | Image pairs | Input SHA-256 |
| --- | ---: | ---: | ---: | ---: | --- |
| noaa-east | 2601 | 2369301703 | 3587248044 | 15 | c8057a9c718c1a2789fcebb737563c29a6d873fac61f26150b5e7b0f1fc282a6 |
| noaa-gulf | 1110 | 1031566078 | 1587055021 | 5 | 52423ab27af1db2344665f360a413d7b5369d44bd01188dec21556f571ec6fd8 |
| noaa-lakes-rivers | 1662 | 1219304707 | 1878789310 | 10 | 2f5fe4c95e6b6ecfe425c97d642151fae161fb590b74504a734c6dbfb0d0994c |
| noaa-north | 1193 | 1741890748 | 2469652159 | 5 | e2acff7447fd12be9f6abca43e61ae6a036a23424062bfd18a4a8ddd0f57f691 |
| noaa-pacific | 444 | 357478327 | 532726802 | 5 | d7d0252bbd002b3cdd1b8cd4e0c6c18562330e8b186f547b7eeaa85ba9eea077 |
| noaa-west | 925 | 874917600 | 1292258727 | 5 | 427bf5a636d51dca2271dc5d0260fbffde9093f7b0991ee5222c8081f1941592 |
| osea-australia-east | 1490 | 678518193 | 1004271321 | 10 | 70ad94cd9eeccdba9950a4d7fb5996408561d13490440e57abaf9086ba1d2f27 |
| osea-australia-other | 261 | 163281725 | 248364232 | 5 | d4cb50b6f9a5401b5c81f6a30c5cd69c42692a09fbb943f763659af922fb8ce4 |
| osea-australia-west | 1908 | 705353611 | 1113246099 | 5 | 53f5ad11b5462ffe9425e25aa0de1e4ed8575263f6e78ded78f0f767c3a0290e |
| osea-europe-britain | 3583 | 1828920622 | 2705239119 | 5 | fdfdacd064446551cf2d28c9620f0aab96feafb70636f04968f69bceb2baaa97 |
| osea-europe-finland | 1872 | 1626777177 | 2366554102 | 10 | 3a260f63e3c13437d52d27cb4b65949a81fc2e1fbf2ac859b67418afb5da757c |
| osea-europe-north-sea | 444 | 1627378992 | 2390524587 | 5 | 50dc527d33a5d879fbdb5ceccfcdfd3e66d6e285e47438b27168eb0d6e0d616e |
| osea-europe-norway | 1171 | 1416694987 | 2031611880 | 10 | f1c7e93df1a1a1c8ec3652b4fe1b1f15f4ac8b5ebe7d92ce5d1a3e3900f018ac |
| osea-europe-norway-north | 3455 | 1654073590 | 2350008480 | 10 | 2810c2ce21bc66078920a983c75504fd215d5e7583377b662477c16e1ff1a31c |
| osea-europe-southeast | 2497 | 1359573397 | 1961401609 | 15 | 081daaac40f122bb66eb95db054ea171404e16a7b1cc7fb101deb6656f2f4d40 |
| osea-europe-southwest | 5702 | 1703280734 | 2445116687 | 5 | 928e15f4763e3095d927390fcfbe20210c7ca39f917232c945f4ab67944554e0 |
| osea-europe-straits | 1369 | 1648285615 | 2385484151 | 5 | 0c1cf990a2dc4c814caecb59266db3662bf915faea34f1238a1ed7da0d334518 |
| osea-japan | 1633 | 1088193138 | 1605822729 | 10 | 14758455fe8e9ca590cadc0b259dab1b2d94ac940b1c0c9e79d846a1e6ffad3e |

## Other packs

| ID | Download bytes | Installed bytes | Input SHA-256 |
| --- | ---: | ---: | --- |
| brazil-raster | 0 | 0 | 1496cd4808c59563587cc24acf32e3579e0fb734081b3925ed6c404268e3102b |
| peru-raster | 0 | 0 | bcc9a12f5902beb978b7f3c50e772d0689a428b690d338b4e3d53ebeece74c48 |
| tides-currents | 1737101 | 7958517 | c5f92a94dfdd029b6493dfad628df5935fd3141eb7493078eb847de94a0274ba |
| world-3d | 609309258 | 956665984 | 73710f27ba31a46847239877dbe761cbea8f640e5856ccbc8447e4588ea6fa2a |
| world-shapes | 1213517007 | 1294000912 | c8ce5f4e0d2eb187c18a57dcc1cb138363a9a0093ee029d75190c0a39a50b754 |

* `world-shapes` uses the same basemap catalogue as the [previous review](chart-union-1038.md). The code that reads the four editions and computes their fingerprints is unchanged, so the approval keeps the same fingerprints. The publisher compares them with the built pack.
* `world-3d` uses the GEBCO 2026 grid only, as in the [earlier review](world-3d-967.md).
* `tides-currents` uses the [reviewed free harmonic archive](harmonics-967.md) with an unchanged digest.
* `brazil-raster` and `peru-raster` contain provider instructions only.

## Conditions

The [depth source review](depth-sources-76.md) covers the Japan, Australia and Europe inputs and binds the three OSEA catalogue digests above. Retain the ODbL notices and the credits for all depth inputs. The NOAA agreement digests are unchanged. Preserve the full NOAA agreement, origin and modification disclosure. See [source conditions](../redistribution.md). This review does not cover regional terrain, which requires separate evidence.

Unofficial evaluation data. Not for navigation.
