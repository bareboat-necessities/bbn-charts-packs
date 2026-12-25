# Western, southern and northern Australia regional terrain

Reviewed on December 24, 2026 for the exact [manifest](osea-australia-west-3d.manifest.json) from [regional job 159769619114](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/51683620287/job/159769619114). The [public catalogue](https://github.com/bareboat-necessities/bbn-charts-packs/releases/download/catalog-v1/catalog.json) determines availability.

## Coverage and installed data

The zoom 0 through 12 mask contains 147,048 tiles, including 108,982 at zoom 12. All thirteen counts and the tile index digest matched a separate calculation from the mask. The mask equals the `osea-australia-west` chart coverage. The job's reader decoded all tiles offline. The [installed database report](installed.json) matches the manifest for all 13 source, edition and datum combinations, including blends. The [completion record](verified.txt) identifies this pack.

The pinned exporter planned 118,054 distinct input requests from 11,661 windows. It completed that request set and verified 54,517 registered regional inputs. Not all providers have coverage in every window. The installed tiles use GEBCO, Copernicus GLO-90 and Copernicus GLO-30 only. The pack contains elevations and notices only. Its build prepares no charts. The manifest names the chart collections around the region, here OSEA Australia, and these source records equal those of the [reviewed chart packs](../../chart-union-1038.md).

## Source review

* The [GEBCO 2026 grid](https://doi.org/10.5285/4f68d5c7-45eb-f999-e063-7086abc036fa) is resampled and blended under the [GEBCO grid terms](https://www.gebco.net/data-products/gridded-bathymetry/terms-of-use), read on December 22, 2026. The grid is in the public domain and may be adapted, with source acknowledgement and no suggestion of endorsement or official status. GEBCO states that it should not be used for navigation or safety at sea. Repeated GEBCO labels in the report preserve multiple contributions. Blended visual sea level cannot establish safe clearance.
* The 2021 AWS inputs are Copernicus GLO-30 Public and GLO-90, including EGM2008 heights. The [public licences](https://dataspace.copernicus.eu/sites/default/files/media/files/2025-06/copernicus_contributing_mission_data_access_v2_cop_dem_licenses.pdf), read on December 22, 2026, grant distribution and adaptation with the adapted-product notices and liability sentences. The embedded [terrain credits](../../../../LICENSES/TERRAIN.md) carry both. The GLO-90 credit there omits the trademark sign, so the [release notices](../../../release-notices.md) supply the exact wording. The report contains no restricted Copernicus product or other elevation provider.
* The surrounding OSEA charts use the reviewed Australian catalogue with SHA-256 `5eaa218caa1bfeaaa2d797cb3f9903fb6d67561ccff73803ae5755051366c89a`. The [depth source review](../../depth-sources-76.md) covers their depth inputs and binds this exact catalogue. The [shoreline review](../../shoreline-967.md) and [OSM and OSEA credits](../../../../LICENSES/OSEA-NOTICES.md) apply. The [OSM terms](https://www.openstreetmap.org/copyright) require credit and ODbL for adapted databases.
* No NOAA charts surround this region. The pack uses no NOAA relief.

All embedded notice digests matched the repository files.

## Integrity and timing

The [report archive](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/51683620287/artifacts/17808512709) matched SHA-256 `5ca3eb0581640230ce0902fe47c61d6602b52b9257ba1ad22fae12e06b7234d7`. The generator checked the local volumes before staging. All uploaded assets matched the GitHub draft inventory by name, size and SHA-256.

| Asset | Bytes | SHA-256 |
| --- | ---: | --- |
| Manifest | 7,093 | `d9290d3fa3b55c799da6b15d467f4bad93b5a7f0215d954d8d668c9a9a57d808` |
| Volume 001 | 196,792,653 | `74fd3207c1c28c7882e5d349a22672e1dbab98b0e1b4c1d096669d5ea91fd7af` |

On hosted Linux amd64, acquisition took 71.31 seconds, input verification 34.17 seconds, composition 89.77 seconds and compression 1.49 seconds. Offline installation of 274,496,811 bytes took 1.26 seconds. Verification took 0.41 seconds and full offline decoding 2.73 seconds. Physical Raspberry Pi performance remains unmeasured.
