# NOAA North regional terrain

Reviewed on December 22, 2026 for the exact [manifest](noaa-north-3d.manifest.json) from [regional job 157989908311](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/51153203421/job/157989908311). The [public catalogue](https://github.com/bareboat-necessities/bbn-charts-packs/releases/download/catalog-v1/catalog.json) determines availability.

## Coverage and installed data

The zoom 0 through 12 mask contains 2,187,602 tiles, including 1,637,296 at zoom 12. All thirteen counts and the tile index digest matched a separate calculation from the manifest geometry. The mask equals the published `noaa-north` chart coverage. The job's reader decoded all tiles offline. The [installed database report](installed.json) matches the manifest for all 23 source, edition and datum combinations, including blends. The [completion record](verified.txt) identifies this pack.

The pinned exporter planned 1,135,163 distinct input requests from 116,405 windows. It completed that request set and verified 404,982 registered regional inputs. Not all providers have coverage in every window. Only GEBCO, NOAA Coastal Relief Models, Copernicus GLO-90 and Copernicus GLO-30 supplied cached elevation tiles. All 4,189 prepared chart identities and revision fingerprints, 2,556 NOAA and 1,633 OSEA Japan, matched the installed inventories in the [chart validation reports](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/51160676243). All source records shared with the public catalogue are identical.

## Source review

* The [GEBCO 2026 grid](https://doi.org/10.5285/4f68d5c7-45eb-f999-e063-7086abc036fa) is resampled and blended under the [GEBCO grid terms](https://www.gebco.net/data-products/gridded-bathymetry/terms-of-use), read on December 22, 2026. The grid is in the public domain and may be adapted, with source acknowledgement and no suggestion of endorsement or official status. GEBCO states that it should not be used for navigation or safety at sea. Repeated GEBCO labels in the report preserve multiple contributions. Blended visual sea level cannot establish safe clearance.
* NOAA National Centers for Environmental Information (2023), [Coastal Relief Models](https://doi.org/10.25921/5ZN5-KN44). They supplied 100 input tiles, used only in blends with approximate visual sea level. The provider reports a combined 2023 and 2025 edition label. The recorded [relief review](../../../december-source-review.md#regional-relief) covers these public NOAA data. NOAA provides no warranty. **Do not use for navigation.**
* The 2021 AWS inputs are Copernicus GLO-30 Public and GLO-90, including EGM2008 heights. The [public licences](https://dataspace.copernicus.eu/sites/default/files/media/files/2025-06/copernicus_contributing_mission_data_access_v2_cop_dem_licenses.pdf), read on December 22, 2026, grant distribution and adaptation with the adapted-product notices and liability sentences. The embedded [terrain credits](../../../../LICENSES/TERRAIN.md) carry both. The GLO-90 credit there omits the trademark sign, so the [release notices](../../../release-notices.md) supply the exact wording. The report contains no restricted Copernicus product or other elevation provider.
* The overlapping OSEA charts use the reviewed [Japanese catalogue](../../pacific-inputs-967.md) with SHA-256 `536bea488fff1e567b1a96abb7399fd660b36c742338b01e89d865fd47255e4f`. The recorded [NIED and GEBCO depth review](../../pacific-and-iwls.md), [shoreline review](../../shoreline-967.md) and [OSM and OSEA credits](../../../../LICENSES/OSEA-NOTICES.md) apply. The NIED page was not read again for this pack.
* The [NOAA ENC agreement](../../../../LICENSES/NOAA-ENC.txt) must be accepted before access. Its wording matches the [current agreement](https://charts.noaa.gov/ENCs/Agreement.shtml) apart from headings, spacing and registered marks. The native reader passed the missing-consent and altered-agreement refusal tests with this manifest.

All four embedded notice digests matched the repository files.

**Upstream change.** The live Japanese catalogue was replaced on December 22 after this pack read its inputs and now has SHA-256 `f2f7cc6eb0b28b0a3b181303e2dfc52b708d420f965ba48c0a88f47634b3ef72`. This review covers only the earlier snapshot, which the public Japanese charts also use. It does not approve builds from the new catalogue.

## Integrity and timing

The [report archive](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/51153203421/artifacts/17606952100) matched SHA-256 `02b2f8405102add558b3f376e1467b788cddbccbdf0d16464e4eb9ba0299c330`. The generator checked the local volumes before staging. All uploaded assets matched the GitHub draft inventory by name, size and SHA-256.

| Asset | Bytes | SHA-256 |
| --- | ---: | --- |
| Manifest | 9,272 | `3c1185cbcc5aa466470ed3cb976bf8ff45074109385c52d11340a733658c1986` |
| Volume 001 | 1,887,436,800 | `45c46a6118368fc7c9a49112fda172ce22cdfea0e9f2a04c0985df09a1aafb75` |
| Volume 002 | 124,760,610 | `c120d41a97ae02dfd78deddd1fae825dcf195b930b9164f39198bed859721979` |

On hosted Linux amd64, acquisition took 5,036.27 seconds, input verification 553.82 seconds, composition 5,725.48 seconds and compression 24.17 seconds. Offline installation of 2,981,751,347 bytes took 10.16 seconds with 55,248 KiB peak resident memory. Verification took 4.37 seconds and full offline decoding 39.08 seconds. Physical Raspberry Pi performance remains unmeasured.
