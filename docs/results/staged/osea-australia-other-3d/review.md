# Australia surrounding waters and territories regional terrain

Reviewed on December 22, 2026 for the exact [manifest](osea-australia-other-3d.manifest.json) from [regional job 157989908350](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/51153203421/job/157989908350). The [public catalogue](https://github.com/bareboat-necessities/bbn-charts-packs/releases/download/catalog-v1/catalog.json) determines availability.

## Coverage and installed data

The zoom 0 through 12 mask contains 993,670 tiles, including 740,973 at zoom 12. All thirteen counts and the tile index digest matched a separate calculation from the manifest geometry. The mask equals the published `osea-australia-other` chart coverage. The job's reader decoded all tiles offline. The [installed database report](installed.json) matches the manifest for all 15 source, edition and datum combinations, including blends. The [completion record](verified.txt) identifies this pack.

The pinned exporter planned 637,790 distinct input requests from 64,547 windows. It completed that request set and verified 154,346 registered regional inputs. Not all providers have coverage in every window. Only GEBCO, Copernicus GLO-90 and Copernicus GLO-30 supplied cached elevation tiles. All 4,026 prepared chart identities and revision fingerprints, 3,582 OSEA Australia and 444 NOAA, matched the installed inventories in the [chart validation reports](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/51160676243). All source records shared with the public catalogue are identical.

## Source review

The provider pages below were read on December 22, 2026.

* The [GEBCO 2026 grid](https://doi.org/10.5285/4f68d5c7-45eb-f999-e063-7086abc036fa) is resampled and blended under the [GEBCO grid terms](https://www.gebco.net/data-products/gridded-bathymetry/terms-of-use). The grid is in the public domain and may be adapted, with source acknowledgement and no suggestion of endorsement or official status. GEBCO states that it should not be used for navigation or safety at sea. Repeated GEBCO labels in the report preserve multiple contributions. Blended visual sea level cannot establish safe clearance.
* The 2021 AWS inputs are Copernicus GLO-30 Public and GLO-90, including EGM2008 heights. Article 4 of both [public licences](https://dataspace.copernicus.eu/sites/default/files/media/files/2025-06/copernicus_contributing_mission_data_access_v2_cop_dem_licenses.pdf) grants distribution and adaptation. Article 6 requires the adapted-product notices, the liability sentences and no impression of endorsement. The embedded [terrain credits](../../../../LICENSES/TERRAIN.md) carry both notices and both sentences. The GLO-90 credit there omits the trademark sign, so the [release notices](../../../release-notices.md) supply the exact wording. The report contains no restricted Copernicus product or other elevation provider.
* The overlapping charts use the reviewed [Australian catalogue](../../pacific-inputs-967.md) with SHA-256 `c1b3c97a06002deb8a5e81f62e25e2938ee0ae0a21b3b0747c86e9b846f83dd8`. Its [AusBathyTopo 250 m](https://ecat.ga.gov.au/geonetwork/srv/api/records/7ff1f558-8ef4-427b-9696-007b76aab2c6) and [Perth 30 m](https://ecat.ga.gov.au/geonetwork/srv/api/records/61a348f7-077f-476a-b8a2-b8e3feb2a304) records state CC BY 4.0, © Commonwealth of Australia (Geoscience Australia) 2026. The [OSM terms](https://www.openstreetmap.org/copyright) require credit and ODbL for adapted databases. The [shoreline review](../../shoreline-967.md) and [OSM and OSEA credits](../../../../LICENSES/OSEA-NOTICES.md) apply.
* The [NOAA ENC agreement](../../../../LICENSES/NOAA-ENC.txt) must be accepted before access. Its wording matches the [current agreement](https://charts.noaa.gov/ENCs/Agreement.shtml) apart from headings, spacing and registered marks. Both live NOAA catalogues matched the manifest digests. The native reader passed the missing-consent and altered-agreement refusal tests with this manifest.

All four embedded notice digests matched the repository files.

**Upstream change.** The Australian catalogue was replaced at 22:43 UTC on December 22, after this pack was generated. The live file has SHA-256 `601c7e4d94a703b2d488f655bab71219257ce28246e41f8d0b7286d502e5c7a6`. This review covers only the earlier snapshot, which the public Australian charts also use. It does not approve builds from the new catalogue.

## Integrity and timing

The [report archive](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/51153203421/artifacts/17601512311) matched SHA-256 `58c0ec5f871c9e0400e2d201af312761fa6882e4939b2e40f73cde4f9126d7a3`. The generator checked the local volume before staging. Both uploaded assets matched the GitHub draft inventory by name, size and SHA-256.

| Asset | Bytes | SHA-256 |
| --- | ---: | --- |
| Manifest | 8,364 | `d43912b376b2bd3b5be9459af52561c7c510c13ea74ff73150789eb2008b7042` |
| Volume 001 | 1,607,852,486 | `eca573a53b8803e24759c6ca4ba62a84299b19c74917d9b72b2bab053bf43338` |

On hosted Linux amd64, acquisition took 4,301.26 seconds, input verification 368.97 seconds, composition 3,451.13 seconds and compression 64.79 seconds. Offline installation of 2,362,266,951 bytes took 7.09 seconds with 58,284 KiB peak resident memory. Verification took 4.35 seconds and full offline decoding 21.35 seconds. Physical Raspberry Pi performance remains unmeasured.
