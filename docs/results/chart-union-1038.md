# Chart input and installation review, 24 December 2026

The European, harmonic and raster packs come from [run 51708325184](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/51708325184). The Japan and Australia packs come from [run 51681524564](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/51681524564). The NOAA and world packs come from [run 51670864513](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/51670864513). All use the pinned generator `c144b4939d9a01107b6d8c2339e0c884022b39c8`. The report archives matched their GitHub digests. The NOAA packs use the stored NOAA release, whose files were compared with the NOAA chart list before use.

The native union audit compared 33,320 regional references with 31,612 distinct chart IDs. The installed counts match all four upstream inventories and shared revisions agree. See the [audit](chart-union-1038.json) for the regional assignments. The NOAA catalogues and the three OSEA catalogues were downloaded again and matched these inputs.

| Source | Catalogue SHA-256 |
| --- | --- |
| NOAA ENC footprints | `dc6557c9a1ec148a87bafef5692656b0b3355109adecc88d127a5dc277903b2a` |
| NOAA ENC active list | `c14c611e4f3a2791071fa46bd71b4aa1c3cdcf5f4759ad90f698901fce8e94eb` |
| OSEA Japan | `cca34205382fddef80ba24c7930f18d4bb5a66c50e67fcce270bda51614afbce` |
| OSEA Australia | `5eaa218caa1bfeaaa2d797cb3f9903fb6d67561ccff73803ae5755051366c89a` |
| OSEA Europe | `ffd0c7f5ef7efdee1c501836795ee35771252deb6d7a0d27db0e3e2fe0784260` |

Byte counts can vary between builds. All 140 local and installed image pairs matched. The PNG hashes of all pairs were recomputed. All prepared and installed inventories matched. Each European region totals less than 2,000,000,000 compressed bytes across all volumes. The [size check](regional-terrain-staging.md#european-aggregate-size-check) explains the borders.

| ID | References | Download bytes | Installed bytes | Image pairs | Input SHA-256 |
| --- | ---: | ---: | ---: | ---: | --- |
| noaa-east | 2601 | 2366790564 | 3586591684 | 15 | 06737df92ecdd5bc5ba7bfab11041d62a84111ee1d224df3cc7056f289e4f8fb |
| noaa-gulf | 1110 | 1032092274 | 1586196934 | 5 | 546551e13dfaa25e54dbfb375919cf70d529db480c6bfa8f0e9b0a623389b761 |
| noaa-lakes-rivers | 1662 | 1218114312 | 1879476919 | 10 | 39b1e9eec7ec563362585435da9cc0e48084eb4824b7a9f141264dd67b6b3e72 |
| noaa-north | 1193 | 1740991428 | 2469166272 | 5 | b348f01d6129082aaa7ad85fe986d4ee08d4756a125a5749d9595a31686ca242 |
| noaa-pacific | 444 | 357626634 | 532816002 | 5 | c469eefe18cebf8c0e75007eb07f378629c26704fb0e1bb9158dee70ed0b687d |
| noaa-west | 925 | 874797822 | 1292349561 | 5 | 3c919cb8bd09ff64ba9dfe56442a20e4b29c456ee76490abdc6ff4ea097e9a39 |
| osea-australia-east | 1490 | 731269938 | 1063801543 | 10 | 6b0089f8dbaf29f9731e4704cec827456525b6a143940469f4234ecd74e9b446 |
| osea-australia-other | 261 | 174290878 | 258613924 | 5 | 35ff67ea5559ed34adbf5a6c21eb3bed53c7e981e5e77ea818aee9aa21f2f56e |
| osea-australia-west | 1908 | 734723330 | 1147945867 | 5 | 30b17fce19184f820bd9ebab12e00e3e7c042e0460f133f0c7e02468e7bef296 |
| osea-europe-britain | 3583 | 1924617296 | 2893857995 | 5 | 470022e6eba30031642afda4d0286f9fc3c97abefac4b87bbdbe8a8b5b41aaca |
| osea-europe-finland | 1872 | 1863456161 | 2580672961 | 10 | 4ad647811ca7d0edafde248fde72e099075f24693b2c3119d898dbdebcf36e71 |
| osea-europe-north-sea | 444 | 1845567681 | 2667648919 | 5 | af4ac5a13e0777b6984dbf698d7b37647e16c7dc2caa74f2e53cfe7d74fc09db |
| osea-europe-norway | 1171 | 1599581800 | 2242072607 | 10 | 5f9e0b0410961d9fd644557e8136cd72d504f1f5d6730fe4fcf1fa5afb7721cf |
| osea-europe-norway-north | 3455 | 1864391197 | 2584938702 | 10 | b5f153bc7158138f870aed9663ac73585ead695a6c84774d40dad3373e383c62 |
| osea-europe-southeast | 2497 | 1537672489 | 2135991691 | 15 | 30c9666b09a6266b68abfc8d605bf83f5a4dd6c3f5119141e0801128b1711745 |
| osea-europe-southwest | 5702 | 1875396165 | 2633812465 | 5 | 6d08df4218f331704fb269e8b7b010ee1253d7ae515c0fd3bc3ef521cc3990ef |
| osea-europe-straits | 1369 | 1853570868 | 2599451765 | 5 | 382ffc0e58e3fbf9453007d59afc4cd2cb4eb01f5835c73852342f08b8a6dd32 |
| osea-japan | 1633 | 1178059521 | 1711128692 | 10 | a0813cfc5bf5af111a428bf7e3aab6ccd5eb27e67ea3b570a1937245fe55fa4c |

## Other packs

| ID | Download bytes | Installed bytes | Input SHA-256 |
| --- | ---: | ---: | --- |
| brazil-raster | 0 | 0 | 23d6df84647ab1ba772a93651157b5bc11d77a2df018801b432e0e8e652dfc90 |
| peru-raster | 0 | 0 | 67073627447819119c0cfd571510e6f11f413eaeba9c4ad2e7ed49b528157f54 |
| tides-currents | 1737100 | 7958517 | 2aec32e01b15e1a3f5fbda5633f8d89130a29882ea7918d7bb89fb41ca90e59f |
| world-3d | 609308567 | 956665984 | 18e97df8ff1b9bfed44abad15a34f3d7176c1b50d8ce22f16f6735b00511fbb3 |
| world-shapes | 1213516998 | 1294000912 | 2c83395bc05388e2464dfe761b00ab49eb52cfc9a3017fa94db86b839838fff5 |

* `world-shapes` uses the same four basemap editions and fingerprints as the [earlier review](shoreline-967.md).
* `world-3d` uses the GEBCO 2026 grid only, as in the [earlier review](world-3d-967.md).
* `tides-currents` uses the [reviewed free harmonic archive](harmonics-967.md) with an unchanged digest.
* `brazil-raster` and `peru-raster` contain provider instructions only. Their content digests equal the public releases.

## Conditions

The [depth source review](depth-sources-76.md) covers the new Japan, Australia and Europe inputs and binds the three OSEA catalogue digests above. Retain the ODbL notices and the credits for all depth inputs. The NOAA agreement digests are unchanged. Preserve the full NOAA agreement, origin and modification disclosure. All embedded notice digests matched the repository files. See [source conditions](../redistribution.md). This review does not cover regional terrain, which requires separate evidence.

Unofficial evaluation data. Not for navigation.
