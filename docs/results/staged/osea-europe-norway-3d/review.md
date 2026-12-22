# Norway regional terrain

Reviewed on December 22, 2026 for the exact [manifest](osea-europe-norway-3d.manifest.json) from [regional job 157989908342](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/51153203421/job/157989908342). The [public catalogue](https://github.com/bareboat-necessities/bbn-charts-packs/releases/download/catalog-v1/catalog.json) determines availability.

## Coverage and installed data

The zoom 0 through 12 mask contains 492,268 tiles, including 367,197 at zoom 12. All thirteen counts and the tile index digest matched a separate calculation from the manifest geometry. The mask equals the published `osea-europe-norway` chart coverage. The job's reader decoded all tiles offline. The [installed database report](installed.json) matches the manifest for all 15 source, edition and datum combinations, including blends. The [completion record](verified.txt) identifies this pack.

The pinned exporter planned 324,847 distinct input requests from 36,169 windows. It completed that request set and verified 139,129 registered regional inputs. Not all providers have coverage in every window. Only GEBCO, Copernicus GLO-90 and Copernicus GLO-30 supplied cached elevation tiles. All 8,624 prepared OSEA Europe chart identities and revision fingerprints matched the installed inventories in the [chart validation reports](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/51160676243). All source records shared with the public catalogue are identical.

## Source review

* The [GEBCO 2026 grid](https://doi.org/10.5285/4f68d5c7-45eb-f999-e063-7086abc036fa) is resampled and blended under the [GEBCO grid terms](https://www.gebco.net/data-products/gridded-bathymetry/terms-of-use), read on December 22, 2026. The grid is in the public domain and may be adapted, with source acknowledgement and no suggestion of endorsement or official status. GEBCO states that it should not be used for navigation or safety at sea. Repeated GEBCO labels in the report preserve multiple contributions. Blended visual sea level cannot establish safe clearance.
* The 2021 AWS inputs are Copernicus GLO-30 Public and GLO-90, including EGM2008 heights. The [public licences](https://dataspace.copernicus.eu/sites/default/files/media/files/2025-06/copernicus_contributing_mission_data_access_v2_cop_dem_licenses.pdf), read on December 22, 2026, grant distribution and adaptation with the adapted-product notices and liability sentences. The embedded [terrain credits](../../../../LICENSES/TERRAIN.md) carry both. The GLO-90 credit there omits the trademark sign, so the [release notices](../../../release-notices.md) supply the exact wording. The report contains no restricted Copernicus product or other elevation provider.
* The overlapping charts use the reviewed European catalogue with SHA-256 `6904a7b805b6f00f3820a2458589da063dff44c87d88f242290a98558cb7fdc2`, which was still the live file at review. Its Kartverket, Syke, PANGAEA, SOCIB, EMODnet and Rijkswaterstaat depth layers are covered by the approved decisions in [reviews.json](../../../../reviews.json), each bound to this catalogue or its named dataset, and the [European catalogue review](../../europe-72.md). Those provider pages were not read again for this pack. The [shoreline review](../../shoreline-967.md) and [OSM and OSEA credits](../../../../LICENSES/OSEA-NOTICES.md) apply. The [OSM terms](https://www.openstreetmap.org/copyright) require credit and ODbL for adapted databases.
* The pack uses no NOAA chart or relief input.

All four embedded notice digests matched the repository files.

## Integrity and timing

The [report archive](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/51153203421/artifacts/17605536987) matched SHA-256 `f95cd7593fea413b6045bc083d2053b3d525320ed1fc932f9665a519a676b66a`. The generator checked the local volumes before staging. All uploaded assets matched the GitHub draft inventory by name, size and SHA-256.

| Asset | Bytes | SHA-256 |
| --- | ---: | --- |
| Manifest | 7,369 | `ed18513eb2e11ee754b8c020e7c76af6e1bd97c0872353dc77c0f1690f3546de` |
| Volume 001 | 606,314,696 | `f0deb6033de38d040664f7722102d3bb1be58178000323f2d6cc2bc150d9719b` |

On hosted Linux amd64, acquisition took 2,343.84 seconds, input verification 322.95 seconds, composition 1,795.43 seconds and compression 6.90 seconds. Offline installation of 864,926,743 bytes took 2.16 seconds with 58,200 KiB peak resident memory. Verification took 1.37 seconds and full offline decoding 8.03 seconds. Physical Raspberry Pi performance remains unmeasured.
