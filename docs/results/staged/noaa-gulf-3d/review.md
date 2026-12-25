# NOAA Gulf regional terrain

Reviewed on December 24, 2026 for the exact [manifest](noaa-gulf-3d.manifest.json) from [regional job 159769619114](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/51683620287/job/159769619114). The [public catalogue](https://github.com/bareboat-necessities/bbn-charts-packs/releases/download/catalog-v1/catalog.json) determines availability.

## Coverage and installed data

The zoom 0 through 12 mask contains 65,622 tiles, including 48,285 at zoom 12. All thirteen counts and the tile index digest matched a separate calculation from the mask. The mask equals the `noaa-gulf` chart coverage. The job's reader decoded all tiles offline. The [installed database report](installed.json) matches the manifest for all 13 source, edition and datum combinations, including blends. The [completion record](verified.txt) identifies this pack.

The pinned exporter planned 73,988 distinct input requests from 8,417 windows. It completed that request set and verified 36,970 registered regional inputs. Not all providers have coverage in every window. The installed tiles use GEBCO, Copernicus GLO-90 and Copernicus GLO-30 only. The pack contains elevations and notices only. Its build prepares no charts. The manifest names the chart collections around the region, here NOAA, and these source records equal those of the [reviewed chart packs](../../chart-union-1038.md).

## Source review

* The [GEBCO 2026 grid](https://doi.org/10.5285/4f68d5c7-45eb-f999-e063-7086abc036fa) is resampled and blended under the [GEBCO grid terms](https://www.gebco.net/data-products/gridded-bathymetry/terms-of-use), read on December 22, 2026. The grid is in the public domain and may be adapted, with source acknowledgement and no suggestion of endorsement or official status. GEBCO states that it should not be used for navigation or safety at sea. Repeated GEBCO labels in the report preserve multiple contributions. Blended visual sea level cannot establish safe clearance.
* The 2021 AWS inputs are Copernicus GLO-30 Public and GLO-90, including EGM2008 heights. The [public licences](https://dataspace.copernicus.eu/sites/default/files/media/files/2025-06/copernicus_contributing_mission_data_access_v2_cop_dem_licenses.pdf), read on December 22, 2026, grant distribution and adaptation with the adapted-product notices and liability sentences. The embedded [terrain credits](../../../../LICENSES/TERRAIN.md) carry both. The GLO-90 credit there omits the trademark sign, so the [release notices](../../../release-notices.md) supply the exact wording. The report contains no restricted Copernicus product or other elevation provider.
* No OSEA charts surround this region.
* The [NOAA ENC agreement](../../../../LICENSES/NOAA-ENC.txt) must be accepted before access. The manifest binds the reviewed agreement digest.

All embedded notice digests matched the repository files.

## Integrity and timing

The [report archive](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/51683620287/artifacts/17808512709) matched SHA-256 `5ca3eb0581640230ce0902fe47c61d6602b52b9257ba1ad22fae12e06b7234d7`. The generator checked the local volumes before staging. All uploaded assets matched the GitHub draft inventory by name, size and SHA-256.

| Asset | Bytes | SHA-256 |
| --- | ---: | --- |
| Manifest | 7,514 | `ee132e4486796a6c221a250d8fd02105d9bfbc21cbf1161ef1ea4ea0cd5b3741` |
| Volume 001 | 98,107,212 | `c93129a39e8994804618c28e61b94965d5ef677753f567c56b4f8e0f9893af12` |

On hosted Linux amd64, acquisition took 42.58 seconds, input verification 22.63 seconds, composition 41.13 seconds and compression 0.78 seconds. Offline installation of 143,342,223 bytes took 0.29 seconds. Verification took 0.24 seconds and full offline decoding 1.25 seconds. Physical Raspberry Pi performance remains unmeasured.
