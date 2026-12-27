# Chart input and installation review, 27 December 2026

All packs on this page come from [run 52138183543](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/52138183543) and use the pinned generator `8dfd3df207e27dbd1deef222a8e935fa4c2a4a84`. The chart packs are the first ones with [routing data](../../README.md#routing-data). The figures come from the job logs of that run. The report archives were not downloaded for this review.

The review approves the 12 OSEA chart packs and the 5 other packs. The 6 NOAA chart packs passed the same checks but are not approved here. They use a newer NOAA release than the public regional 3D packs, and the catalogue accepts only one release at a time. They follow together with the new 3D packs.

The native union audit compared 33,320 regional references with 31,612 distinct chart IDs. The installed counts match all four upstream inventories and shared revisions agree. See the [audit](chart-union-130.json) for the regional assignments. The OSEA results equal those of the [previous review](chart-union-1131.md).

Every input checksum below was calculated again outside the workflow from the repository files and the public catalogues. The first 12 digits match the revision that the run printed for 22 of the 23 packs. The harmonic pack does not print its revision. The same calculation reproduces its published checksum of 25 December.

| Source | Catalogue SHA-256 |
| --- | --- |
| NOAA ENC footprints | `f9e7c8d872528db61e6cbda331fc579b39fca83a37756eca60f4d91ff31c7326` |
| NOAA ENC active list | `bc36cde853418fc42c6ed54415e5f4e760084928cf727135d0afd8b56baea3d7` |
| OSEA Japan | `1cfee870040d0f58b7533baaeb3fc2b3d914ac6549df0e2d716b8695b51097e6` |
| OSEA Australia | `ebfdf300d9092868b4016ff88fe6341cb550fb1b4e8d20c22b530a83ca49671b` |
| OSEA Europe | `fd2f3316289b453532aa65950899e04eba63df82e77f4b01a5df5da85b0a9490` |

Byte counts can vary between builds. The logs record 140 local and installed image pairs, and all of them match. The columns before and after routing data compare the public packs of 25 December with this run. NOAA packs also contain newer charts.

Each European region totals less than 2,000,000,000 compressed bytes across all volumes. Britain is the largest and has 45,722,437 bytes left. A larger chart update or a routing mesh would need new borders.

| ID | References | Download bytes | Before routing data | Installed bytes | Routing bytes | Image pairs | Input SHA-256 |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | --- |
| noaa-east | 2601 | 2667138633 | 2369356672 | 5162512300 | 1575284736 | 15 | e8b1be639dc8471374208f1b66f630d021381a7f863a242a9a62d65471a78c1a |
| noaa-gulf | 1110 | 1157746810 | 1031279361 | 2219141549 | 633208832 | 5 | f117d2b195fc659dc38578694c4b018c22d25f3fa99404a93b0d632f0c5c3df3 |
| noaa-lakes-rivers | 1662 | 1374811680 | 1219249087 | 2681400510 | 803115008 | 10 | 1377b6dc2dfb890c54024a64bfb37c409af891701e46c7ae423d34e6299ca9d1 |
| noaa-north | 1193 | 2026367375 | 1742084053 | 3765921471 | 1296678912 | 5 | e005c70eccc528687b2cd2f68565a1d141820842d64e7c35cb2ec1bc91bf3554 |
| noaa-pacific | 444 | 395130691 | 357435134 | 698123282 | 165335040 | 5 | 1715e281266d6d96000f6d7d4456638fce79e9a46013da46e91346ffccf9675d |
| noaa-west | 925 | 1003296397 | 874695681 | 1945709991 | 653402112 | 5 | 4b25013d127b17dae43ea8c929f7f1779b572693bf5d37fc158a9f61ad081a76 |
| osea-australia-east | 1490 | 762819706 | 678142288 | 1352005337 | 347783168 | 10 | 34a5ff5cc6a6895e4fcbdd283fff7cd41c12214fbaa45d239709746b2b2adae3 |
| osea-australia-other | 261 | 166198678 | 163225421 | 263462088 | 15056896 | 5 | 1f6e6f82559f5732fba6ab2545c0270d864120f751a6483e74fac34f0fea0563 |
| osea-australia-west | 1908 | 763398636 | 703492441 | 1365608851 | 253186048 | 5 | 5fc348fcec45383ecb780b202d9e8af4a7160345e858a781c459e1d1035e30f5 |
| osea-europe-britain | 3583 | 1954277563 | 1828805884 | 3788606543 | 1083142144 | 5 | 44aca2f2ef51ffe75dafdec8cb506f5792b7e70a3f0baf98298b68d6acdf0885 |
| osea-europe-finland | 1872 | 1927022384 | 1625703931 | 3753820150 | 1388199936 | 10 | e8692d622e867ecf5449ea31205e0f61e618d58cdcd573c81d19a57aef18d2c2 |
| osea-europe-north-sea | 444 | 1899849738 | 1625081639 | 3256971947 | 865550336 | 5 | 5d1f62bd44ed9158df6ad244fbd3ed0bf429b68cdc6e292c7ae0593ca1aecd7a |
| osea-europe-norway | 1171 | 1630893789 | 1416193377 | 2865692648 | 834109440 | 10 | be344c85b769c842da1c03ce7b5a550b79bd44f4bdf0496f716a6859757e26a4 |
| osea-europe-norway-north | 3455 | 1926408399 | 1655181512 | 3518056608 | 1167683584 | 10 | 0d815e751a03064ef1dc5a3d475a6183abff310dc78c4709357dcda7cee89aff |
| osea-europe-southeast | 2497 | 1507614477 | 1359772582 | 2677787913 | 717107200 | 15 | bf704a4f451616d9cd9db195d7dd2e9a090d6e8484c0e03f969bbb6279dc16e2 |
| osea-europe-southwest | 5702 | 1875047509 | 1703289243 | 3192718607 | 747511808 | 5 | 4bdf6447fb41c656141e745d901214a41b80ff77d946bcf19b9fcb0789ff527c |
| osea-europe-straits | 1369 | 1884891631 | 1646547990 | 3466688887 | 1080274944 | 5 | c91a1269ce7e5f142c50e51b534dba60c6dcbd9a52c84d25fef768be2c006a45 |
| osea-japan | 1633 | 1225448758 | 1087943970 | 2251860233 | 646045696 | 10 | fff443ea651607412e7322d15d4833af3b868681ae3400eee4fc44340722d43e |

## Other packs

| ID | Download bytes | Installed bytes | Input SHA-256 |
| --- | ---: | ---: | --- |
| brazil-raster | 0 | 0 | ec94c79ff73cc3e854091539ecafafa24a1b073d3c68b172a9516a52383bec91 |
| peru-raster | 0 | 0 | ddc517829a4d7b4e4146e8542f8b4ab5d4520fc89e4f370c065fb93f1655c919 |
| tides-currents | 1737101 | not logged | 3be418c00bc56455f2c5783fdaad57750665841738d5d77806d8f543c8973929 |
| world-3d | 609302866 | 956665984 | 4a9d3d4dd03ae7b6629bbe4f9de2eddeb429a66e31ca73cd108ff1d21074dae6 |
| world-shapes | 1213517002 | 1294000912 | 91869cfa619a9829f8c35307b88f73c985bf9ee909b92bd5cae6c2b62fe06a74 |

* `world-shapes` uses the same basemap catalogue as the previous review, so the approval keeps the fingerprints of the four editions. The publisher compares them with the built pack.
* `world-3d` uses the GEBCO 2026 grid only, as in the [earlier review](world-3d-967.md). Its checksum includes the ISO week 2026-W52.
* `tides-currents` uses the [reviewed free harmonic archive](harmonics-967.md) with an unchanged digest.
* `brazil-raster` and `peru-raster` contain provider instructions only.

## Native readers

The four hosted readers for this generator consumed the same reference packs in [run 52138065166](https://github.com/bareboat-necessities/bbn-chartplotter/actions/runs/52138065166): Linux and Windows, each on amd64 and arm64.

## Conditions

The [depth source review](depth-sources-76.md) covers the Japan, Australia and Europe inputs and binds the three OSEA catalogue digests above. Retain the ODbL notices and the credits for all depth inputs. Routing data is derived from the same charts and falls under the same terms. See [source conditions](../redistribution.md). This review does not cover regional terrain, which requires separate evidence.

Unofficial evaluation data. Not for navigation.
