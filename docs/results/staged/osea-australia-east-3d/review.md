# Eastern Australia and Tasmania regional terrain

Reviewed on December 24, 2026 for the exact [manifest](osea-australia-east-3d.manifest.json) from [regional job 159769619058](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/51683620287/job/159769619058). The [public catalogue](https://github.com/bareboat-necessities/bbn-charts-packs/releases/download/catalog-v1/catalog.json) determines availability.

## Coverage and installed data

The zoom 0 through 12 mask contains 106,087 tiles, including 78,507 at zoom 12. All thirteen counts and the tile index digest matched a separate calculation from the mask. The mask equals the `osea-australia-east` chart coverage. The job's reader decoded all tiles offline. The [installed database report](installed.json) matches the manifest for all 13 source, edition and datum combinations, including blends. The [completion record](verified.txt) identifies this pack.

The pinned exporter planned 87,240 distinct input requests from 8,493 windows. It completed that request set and verified 38,677 registered regional inputs. Not all providers have coverage in every window. The installed tiles use GEBCO, Copernicus GLO-90 and Copernicus GLO-30 only. The pack contains elevations and notices only. Its build prepares no charts. The manifest names the chart collections around the region, here OSEA Australia, and these source records equal those of the [reviewed chart packs](../../chart-union-1038.md).

## Source review

* The [GEBCO 2026 grid](https://doi.org/10.5285/4f68d5c7-45eb-f999-e063-7086abc036fa) is resampled and blended under the [GEBCO grid terms](https://www.gebco.net/data-products/gridded-bathymetry/terms-of-use), read on December 22, 2026. The grid is in the public domain and may be adapted, with source acknowledgement and no suggestion of endorsement or official status. GEBCO states that it should not be used for navigation or safety at sea. Repeated GEBCO labels in the report preserve multiple contributions. Blended visual sea level cannot establish safe clearance.
* The 2021 AWS inputs are Copernicus GLO-30 Public and GLO-90, including EGM2008 heights. The [public licences](https://dataspace.copernicus.eu/sites/default/files/media/files/2025-06/copernicus_contributing_mission_data_access_v2_cop_dem_licenses.pdf), read on December 22, 2026, grant distribution and adaptation with the adapted-product notices and liability sentences. The embedded [terrain credits](../../../../LICENSES/TERRAIN.md) carry both. The GLO-90 credit there omits the trademark sign, so the [release notices](../../../release-notices.md) supply the exact wording. The report contains no restricted Copernicus product or other elevation provider.
* The surrounding OSEA charts use the reviewed Australian catalogue with SHA-256 `5eaa218caa1bfeaaa2d797cb3f9903fb6d67561ccff73803ae5755051366c89a`. The [depth source review](../../depth-sources-76.md) covers their depth inputs and binds this exact catalogue. The [shoreline review](../../shoreline-967.md) and [OSM and OSEA credits](../../../../LICENSES/OSEA-NOTICES.md) apply. The [OSM terms](https://www.openstreetmap.org/copyright) require credit and ODbL for adapted databases.
* No NOAA charts surround this region. The pack uses no NOAA relief.

All embedded notice digests matched the repository files.

## Integrity and timing

The [report archive](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/51683620287/artifacts/17808717103) matched SHA-256 `5c108e52ae14fc918ab0b4fc9dda67b79c75f2efc7f9b583297b16e56fe21fae`. The generator checked the local volumes before staging. All uploaded assets matched the GitHub draft inventory by name, size and SHA-256.

| Asset | Bytes | SHA-256 |
| --- | ---: | --- |
| Manifest | 7,068 | `ed69876a37e698d0b706773ddb9d3dc6ff579a695f5325ecc3ab19ca2c1f9897` |
| Volume 001 | 147,261,214 | `d16e92db3a6bcc740d35974f3233e4443d33a1fd7a1d3f55b7b496e9baf7c691` |

On hosted Linux amd64, acquisition took 42.91 seconds, input verification 24.44 seconds, composition 58.47 seconds and compression 1.10 seconds. Offline installation of 210,715,603 bytes took 0.54 seconds. Verification took 0.33 seconds and full offline decoding 1.97 seconds. Physical Raspberry Pi performance remains unmeasured.
