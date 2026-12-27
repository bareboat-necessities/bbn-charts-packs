# Britain, Norway and NOAA chart review, 27 December 2026

These packs come from [run 52150828242](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/52150828242) and use the pinned generator `8dfd3df207e27dbd1deef222a8e935fa4c2a4a84`. The run built all 23 chart and base packs with [routing data](../../README.md#routing-data) in the chart packs. The figures come from its job logs. The report archives were not downloaded for this review.

The native union audit compared 33,288 regional references with 31,612 distinct chart IDs. The installed counts match all four upstream inventories and shared revisions agree. See the [audit](chart-union-133.json). Only the European assignments differ from the [previous review](chart-union-130.md), because of the new border. All 19,283 European charts stay assigned.

Every input checksum below was calculated again outside the workflow. The first 12 digits match the revision that the run printed. The logs record 140 local and installed image pairs in the complete run, and all of them match.

| Source | Catalogue SHA-256 |
| --- | --- |
| NOAA ENC footprints | `f9e7c8d872528db61e6cbda331fc579b39fca83a37756eca60f4d91ff31c7326` |
| NOAA ENC active list | `bc36cde853418fc42c6ed54415e5f4e760084928cf727135d0afd8b56baea3d7` |
| OSEA Europe | `fd2f3316289b453532aa65950899e04eba63df82e77f4b01a5df5da85b0a9490` |

## Britain and Norway

Scotland between 57.5° N and 59.5° N moved from Britain to Norway. Both packs stay below 2,000,000,000 bytes at the normal compression level, with 123,769,718 and 170,960,875 bytes left. The former Britain pack needed the second, slower attempt. The moved strip adds no depth source that the Norway pack did not already use. See the [current borders](../../regions/README.md#european-chart-selections).

| ID | References | Download bytes | Public pack before | Installed bytes | Routing bytes | Image pairs | Input SHA-256 |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | --- |
| osea-europe-britain | 3344 | 1876230282 | 1952381851 | 3378178766 | 894517248 | 5 | 0fdfef6570d6dd8c9c38317ef188daa7d79a629bfd1804eb3a4ba4bfa0dbd536 |
| osea-europe-norway | 1378 | 1829039125 | 1630072218 | 3268196330 | 1020223488 | 10 | fead480364f52fb8bd34107c1fe50b1a7b9506aa9187ef2a8bf74c3eb1674ad5 |

## NOAA

The reader refused each pack without the NOAA agreement and with changed terms. The public packs before this review hold an older NOAA release and no routing data. They are approved together with the [regional 3D packs](regional-terrain-staging.md#routing-data-review-december-27-2026) of the same NOAA release, because the catalogue accepts one release at a time.

| ID | References | Download bytes | Public pack before | Installed bytes | Routing bytes | Image pairs | Input SHA-256 |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | --- |
| noaa-east | 2601 | 2667221081 | 2369356672 | 5161463724 | 1575284736 | 15 | e8b1be639dc8471374208f1b66f630d021381a7f863a242a9a62d65471a78c1a |
| noaa-gulf | 1110 | 1157484308 | 1031279361 | 2219104685 | 633208832 | 5 | f117d2b195fc659dc38578694c4b018c22d25f3fa99404a93b0d632f0c5c3df3 |
| noaa-lakes-rivers | 1662 | 1374713128 | 1219249087 | 2681461950 | 803115008 | 10 | 1377b6dc2dfb890c54024a64bfb37c409af891701e46c7ae423d34e6299ca9d1 |
| noaa-north | 1193 | 2027694059 | 1742084053 | 3766646463 | 1296678912 | 5 | e005c70eccc528687b2cd2f68565a1d141820842d64e7c35cb2ec1bc91bf3554 |
| noaa-pacific | 444 | 395135965 | 357435134 | 698131474 | 165335040 | 5 | 1715e281266d6d96000f6d7d4456638fce79e9a46013da46e91346ffccf9675d |
| noaa-west | 925 | 1003215716 | 874695681 | 1945742759 | 653402112 | 5 | 4b25013d127b17dae43ea8c929f7f1779b572693bf5d37fc158a9f61ad081a76 |

## Native readers and conditions

The four hosted readers passed for this generator in [run 52138065166](https://github.com/bareboat-necessities/bbn-chartplotter/actions/runs/52138065166). The [NOAA ENC agreement](../../LICENSES/NOAA-ENC.txt) must be accepted before access. The [depth source review](depth-sources-76.md) covers the European inputs. Retain the ODbL notices and the credits for all depth inputs. See [source conditions](../redistribution.md). Regional terrain has separate reviews.

Unofficial evaluation data. Not for navigation.
