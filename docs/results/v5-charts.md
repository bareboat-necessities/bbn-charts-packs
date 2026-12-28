# Pack v5 chart release review

[Chartplotter `820a411c55c4`](https://github.com/bareboat-necessities/bbn-chartplotter/commit/820a411c55c46db5b4eb6176592399e72dab2b10) and the [pack build](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/52380668444) produced 23 candidates including 18 vector regions. The [previous release](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/52287577433) supplies the December 28 baseline. These figures describe the verified builds. A subsequent build from the same reviewed inputs can differ in time and size.

## Native readers

The [reference workflow](https://github.com/bareboat-necessities/bbn-chartplotter/actions/runs/52376632230) generated four synthetic packs once. The tested merge `3484e84b9f164968d8a929e3fefc86751874ee0a` and pinned generator have the same tree `2d11119cd8e6c9a8b11690f3292c2ef4df080bf2`. The archive digest is `254379db474d3782bb10e46f418f307992d62762af7bf9b5c6abf442ec0898c3`. Its manifest list digest is `d6e3cb9c68335f3af46aa81218a646183a0e38d0696bb5a598baac1f1bec3a51`. All reference file hashes and volume lengths were checked against their manifests.

[linux-amd64](https://github.com/bareboat-necessities/bbn-chartplotter/actions/runs/52376632230/job/162011383863) · [linux-arm64](https://github.com/bareboat-necessities/bbn-chartplotter/actions/runs/52376632230/job/162011384021) · [windows-amd64](https://github.com/bareboat-necessities/bbn-chartplotter/actions/runs/52376632230/job/162011383919) · [windows-arm64](https://github.com/bareboat-necessities/bbn-chartplotter/actions/runs/52376632230/job/162011383888)

## Inventory and display checks

The [audit](v5-coverage.json) compared the union of installed identities with the upstream inventories. Every installed chart revision matches the corresponding prepared revision. All 140 installed views match their local image digests. Coverage and rendering checks complement the separate routing database and depth reference checks.

| Collection | Unique charts | Regional references | Shared references |
| --- | ---: | ---: | ---: |
| Australia | 3,582 | 3,659 | 77 |
| Europe | 19,474 | 20,297 | 823 |
| Japan | 1,633 | 1,633 | 0 |
| NOAA | 7,114 | 7,935 | 821 |

## Routing and depth storage

Routing dropped from 17,679,077,376 bytes to 1,646,678,016 bytes (10.74×). The chart-owned depth indexes add 283,770,880 bytes across the 18 regions. These indexes refer to the original chart records. The routing databases contain 102,485,427 triangles. The table uses installed file lengths and elapsed seconds from the routing preparation step. Verification is timed separately. Parallel jobs share CPU and storage, so these timings are observations from two builds.

| Region | Prior routing bytes | v5 routing bytes | Reduction | Depth index bytes | Prior seconds | v5 seconds |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| noaa-east | 2,494,062,592 | 206,016,512 | 12.11× | 34,705,408 | 440.81 | 288.13 |
| noaa-gulf | 967,839,744 | 78,180,352 | 12.38× | 14,082,048 | 134.88 | 109.17 |
| noaa-lakes-rivers | 1,261,862,912 | 109,559,808 | 11.52× | 15,998,976 | 122.86 | 152.04 |
| noaa-north | 2,235,789,312 | 205,901,824 | 10.86× | 29,343,744 | 464.90 | 478.83 |
| noaa-pacific | 313,614,336 | 30,027,776 | 10.44× | 6,930,432 | 75.24 | 50.49 |
| noaa-west | 1,073,942,528 | 100,524,032 | 10.68× | 11,849,728 | 145.46 | 156.68 |
| osea-australia-east | 347,787,264 | 4,317,184 | 80.56× | 11,984,896 | 44.75 | 64.88 |
| osea-australia-other | 15,060,992 | 192,512 | 78.23× | 3,502,080 | 2.67 | 2.97 |
| osea-australia-west | 253,190,144 | 2,916,352 | 86.82× | 32,149,504 | 18.00 | 35.92 |
| osea-europe-britain | 911,577,088 | 86,220,800 | 10.57× | 28,819,456 | 87.71 | 110.04 |
| osea-europe-finland | 1,420,840,960 | 167,182,336 | 8.50× | 19,582,976 | 206.73 | 158.11 |
| osea-europe-north-sea | 946,700,288 | 347,668,480 | 2.72× | 7,122,944 | 264.42 | 395.47 |
| osea-europe-norway | 1,020,760,064 | 90,730,496 | 11.25× | 10,240,000 | 104.23 | 121.91 |
| osea-europe-norway-north | 1,167,990,784 | 67,600,384 | 17.28× | 11,624,448 | 194.07 | 141.35 |
| osea-europe-southeast | 753,516,544 | 9,097,216 | 82.83× | 10,940,416 | 46.80 | 141.85 |
| osea-europe-southwest | 750,796,800 | 43,909,120 | 17.10× | 12,898,304 | 72.87 | 142.80 |
| osea-europe-straits | 1,097,695,232 | 76,181,504 | 14.41× | 15,937,536 | 129.22 | 139.61 |
| osea-japan | 646,049,792 | 20,451,328 | 31.59× | 6,057,984 | 159.20 | 115.73 |
| **Total** | 17,679,077,376 | 1,646,678,016 | 10.74× | 283,770,880 | 2714.81 | 2805.98 |

## Sources

The [release records](../../reviews.json) bind the exact inputs and source requirements to the generator. The [Japan update](depth-sources-76.md#japan) retains the same bathymetry inventory. Australia and Europe use the previously reviewed catalogues. NOAA uses updated lists with unchanged agreement fingerprints. Each NOAA build tested both consent and denial. The notices match the repository, including the source conditions described in [redistribution](../redistribution.md). The raster entries distribute provider instructions only. The tides and currents entry contains harmonics for on-demand predictions. These packs are for evaluation only and are unsuitable for navigation.

## Verified candidates

| Pack | Download bytes | Installed bytes | Input SHA-256 |
| --- | ---: | ---: | --- |
| brazil-raster | 0 | 0 | `1464829420a52d5cd9d34da4aa226b95c81b4e6e77530c1a346945d5c28bde31` |
| noaa-east | 2,481,408,883 | 3,822,758,181 | `2c40ec9ffd8983dece72f0f36703cfb9716b3591870012f447a9162bb1c3de35` |
| noaa-gulf | 1,075,882,550 | 1,676,978,789 | `fe01a4e1cc5c9f9e26cbe5874c25f2c89a2e3f3d11cc9e04cbeb7384b5337bdc` |
| noaa-lakes-rivers | 1,276,495,912 | 2,001,367,396 | `37d6b284d38b33b8461dfdd131a694fa1d7b896d6eb4279756f90b0e993de900` |
| noaa-north | 1,862,887,815 | 2,703,782,933 | `0d8c9e43b7a6a8a4e9a7aff6edbdbe15478de0be58e56a5b0717a4f96c19dfbc` |
| noaa-pacific | 376,001,714 | 569,528,741 | `f3fffe628500cd9583138f740c1345c872b89253e5b7c2229e6cb754f100fe2c` |
| noaa-west | 928,853,146 | 1,403,850,423 | `079ee27eb10dc77f3c104ea63a8d9e84726a2f48906c11403c1a935b61e648ba` |
| osea-australia-east | 682,854,731 | 1,020,492,434 | `3291850b592fa9d938303dbe20a4a847cb89fd657becbee35ff492865283c352` |
| osea-australia-other | 164,184,432 | 252,062,919 | `b26f20f128f8cc76003f862c35d060f2cd701f6fe47b5ef3ef3fa0e0ab46925d` |
| osea-australia-west | 713,114,404 | 1,148,264,859 | `b4e34ebbcfee8627ab0abde2b8970b6e906d35e86e8223063c406fc5ba623391` |
| osea-europe-britain | 1,740,156,103 | 2,651,427,769 | `1eb0b85590303f64c7975969cba9b0263bdd14134e22355dd29c90411045087f` |
| osea-europe-finland | 1,733,572,838 | 2,620,147,475 | `8568d0532b5cfe6851974fda6e5585faabdbd43eef98fbcf59cdb729448b2747` |
| osea-europe-north-sea | 1,944,540,612 | 2,987,684,521 | `76b45f1cc42a65bf828aa85df0a2e95ecab77a738b3c1999e24baf90d839def3` |
| osea-europe-norway | 1,608,580,828 | 2,346,957,176 | `6cf79006a3ac5acb0b5ee031e542df87be6fbcc414180b11b8822be6dd870298` |
| osea-europe-norway-north | 1,683,220,518 | 2,435,293,866 | `bdd375c79bd9586eba5eb5f2ec458c53edfbe54ac0f86c207295df2106bcc344` |
| osea-europe-southeast | 1,443,031,401 | 2,083,747,364 | `7fb4df1c21c54897ca003f0f2e2423ecd84e0bfd6abbb84b77c5b2331cc63ce5` |
| osea-europe-southwest | 1,739,519,006 | 2,522,076,500 | `9b2a2553baae671e37ee5f8242f5948fd0dad1292fc0729317b88f71efa28568` |
| osea-europe-straits | 1,718,900,523 | 2,533,102,279 | `2b6eedc5234ac3d4557b2509fdf408dc67f00674cd797952f827c50b1e4b1f24` |
| osea-japan | 1,093,446,308 | 1,635,371,340 | `488e6acbdb5439cd6bd4b24339338b77393ba845952667347c5d494dee24b6c7` |
| peru-raster | 0 | 0 | `e361246b3bc8e731ccd1b532834583b7542e23a20b5907e8157321c05f4c495e` |
| tides-currents | 1,737,101 | 7,958,517 | `a00d011ccba81a901e51b234a15ab45216414f76a6e417af262398d6820f47b9` |
| world-3d | 383,592,308 | 527,249,536 | `2ded4afca2320af59adbe2bcd0061568525cf9540ee31797a5bbe344d1cfc00b` |
| world-shapes | 1,213,517,007 | 1,294,000,912 | `b593f595a3f17fbd1880bfe58b9cb5ff042f35ee4a5f64e36ea4980d1c791822` |
