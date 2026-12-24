# Chart input and installation review, 24 December 2026

All packs below come from [pull request run 51474400711](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/51474400711) with the pinned generator `e8c72eae61a95e8edb953f84273fe13e74d1a10b`. The report archives matched their GitHub digests.

The native union audit compared 33,332 regional references with 31,612 distinct chart IDs. The installed counts match all four upstream inventories and shared revisions agree. See the [audit](chart-union-1038.json) for the regional assignments. The NOAA catalogues and the three OSEA catalogues were downloaded again and matched these inputs.

| Source | Catalogue SHA-256 |
| --- | --- |
| NOAA ENC footprints | `f382bae0e9e6c21555d39cbd8580837a5e06b1ff94f781d880bd98e31672f67f` |
| NOAA ENC active list | `09d0a4b1de67b72cac41ad195b02e59d3587c3e3bda43542c22de43f88673b26` |
| OSEA Japan | `a1b51d4816ddd6c36b0ec4ea4adef273071ca7021c9e42f514c9fb064c6b5baa` |
| OSEA Australia | `37f41a1b52fbecfe53750e908d4997ca5ff19ef22fff47a8fb52c21bd669ba1c` |
| OSEA Europe | `226c3ddf3f0a015b3aee6d0ce0f6c5bc5640827874a57e3ae090e69e8fc04bba` |

Byte counts can vary between builds. The PNG hashes of all 140 local and installed image pairs were recomputed and matched. All prepared and installed inventories matched. Each European region totals less than 2,000,000,000 compressed bytes across all volumes. Norway is [divided at 65 degrees north](regional-terrain-staging.md#european-aggregate-size-check).

| ID | References | Download bytes | Installed bytes | Image pairs | Input SHA-256 |
| --- | ---: | ---: | ---: | ---: | --- |
| noaa-east | 2601 | 2369072125 | 3586294138 | 15 | ad412d02b642747fe5d09c961dd23544e982952ab4b89835fec3b6cf98ac4425 |
| noaa-gulf | 1110 | 1032339625 | 1586669855 | 5 | 5cddd8f6ff4305aa1279fd5a0f808c7643253a3001e887887950ba43dd21e612 |
| noaa-lakes-rivers | 1662 | 1218948170 | 1878467424 | 10 | 4640e7c5ec86c1365db9a3543a048dba3e872ce10a8e7a1896c2aea2e3720078 |
| noaa-north | 1193 | 1741398515 | 2469407967 | 5 | 1768721e517d772ab4e7709e50f15a969587221532b1f409057e9698ba002689 |
| noaa-pacific | 444 | 357721651 | 532753524 | 5 | 40542e986f9039ab8b58557874e28f59ee60875676933f4b81b5dd9ed9fdc5de |
| noaa-west | 925 | 875483471 | 1291407552 | 5 | 78a013003531dc6e88a4996c7820e0a3411aec123215b80ca89fa4624f3be594 |
| osea-australia-east | 1490 | 702580404 | 1007051348 | 10 | 536339cea95acefa40360475bef99ea88bba2f2c143fc18028dc4886a20825a5 |
| osea-australia-other | 261 | 166781260 | 247176381 | 5 | 56fc63afec49657b3dd272c6ebdfdf241532acdf9f680d9608e9fd2c437216b2 |
| osea-australia-west | 1908 | 709190153 | 1106378956 | 5 | 1a28a77754a0602c3db9e210c6f1f6521955465a7c5b6dad2da0492fa192ce1b |
| osea-europe-britain | 3942 | 1981905539 | 2962395240 | 5 | 1ef512528cd9a751ec21d58a3682b24491698aeb1b3123002b00cd293fbc101e |
| osea-europe-finland | 2984 | 1964035387 | 2837358715 | 10 | b06632c99148aae09735527559cab590ed3414d6b9135450250f6ce9b3bfc6d2 |
| osea-europe-north-sea | 444 | 1842695819 | 2665892811 | 5 | a8ee0a86f78223120749f2c5c153a6726b99cfc9a3d9417684189bf5b202cf31 |
| osea-europe-norway | 809 | 1347950488 | 1930333763 | 10 | 3d9f55d43ade3a02975ab76c066718dbda2b3ab522565999aaf65c892c41b201 |
| osea-europe-norway-north | 2066 | 1329997105 | 1875849542 | 10 | d57793325a7239bb38df1278e87410aa1b612d8c25ab22964affb7c5d918dc22 |
| osea-europe-southeast | 2497 | 1500505992 | 2084644648 | 15 | 1dd2a4a37ebb758da524e3fdb16c44a184ff6057e4e417dbb35876a6952045f9 |
| osea-europe-southwest | 5702 | 1817261318 | 2540149589 | 5 | a64858e40d2d2ef5e1e6844b7358da6b8fc317199c256fd196d9c2668533119f |
| osea-europe-straits | 1661 | 1969071545 | 2842497033 | 5 | 2b2997a1fdc290d685042b3861bc28ceb90960e232184f323c5b24ee94c8fd53 |
| osea-japan | 1633 | 1167622430 | 1697482143 | 10 | 445e2099d25a45a398a4ed2da41e2074501194da06316062b5902d1addc2569c |

## Other packs

| ID | Download bytes | Installed bytes | Input SHA-256 |
| --- | ---: | ---: | --- |
| brazil-raster | 0 | 0 | e7a02ad33d5d0c075e268c49c995f372dc016298dbd323405a8659c880c40d56 |
| peru-raster | 0 | 0 | 7e70f2f00d3ae663f635e40e44a5d0a30e0493de08b947c9541c6943371399aa |
| tides-currents | 1737100 | 7958517 | 7d5a9cfe54df93048049a5fa173f280ee623a88d733099a521dff0c2deb65b01 |
| world-3d | 609316087 | 956711040 | ef703a47c0eacc34fafb6779d26ef592f392173a7a4e81836ccc6c62f69eff8f |
| world-shapes | 1213517009 | 1294000912 | 37236f1d3de1277fc5d37e2735bd384f50904faf06041fc723b97e9981109aa3 |

* `world-shapes` uses the same four basemap editions and fingerprints as the [earlier review](shoreline-967.md).
* `world-3d` uses the GEBCO 2026 grid only, as in the [earlier review](world-3d-967.md).
* `tides-currents` uses the [reviewed free harmonic archive](harmonics-967.md) with an unchanged digest.
* `brazil-raster` and `peru-raster` contain provider instructions only. Their content digests equal the public releases.

## Conditions

The [depth source review](depth-sources-76.md) covers the new Japan, Australia and Europe inputs and binds the three OSEA catalogue digests above. Retain the ODbL notices and the credits for all depth inputs. The NOAA agreement digests are unchanged. Preserve the full NOAA agreement, origin and modification disclosure. All embedded notice digests matched the repository files. See [source conditions](../redistribution.md). This review does not cover regional terrain, which requires separate evidence.

Unofficial evaluation data. Not for navigation.
