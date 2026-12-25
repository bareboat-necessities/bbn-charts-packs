# NOAA Pacific regional terrain

Reviewed on December 24, 2026 for the exact [manifest](noaa-pacific-3d.manifest.json) from [regional job 159769619083](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/51683620287/job/159769619083). The [public catalogue](https://github.com/bareboat-necessities/bbn-charts-packs/releases/download/catalog-v1/catalog.json) determines availability.

## Coverage and installed data

The zoom 0 through 12 mask contains 823,450 tiles, including 613,472 at zoom 12. All thirteen counts and the tile index digest matched a separate calculation from the mask. The mask equals the `noaa-pacific` chart coverage. The job's reader decoded all tiles offline. The [installed database report](installed.json) matches the manifest for all 27 source, edition and datum combinations, including blends. The [completion record](verified.txt) identifies this pack.

The pinned exporter planned 553,079 distinct input requests from 57,209 windows. It completed that request set and verified 118,799 registered regional inputs. Not all providers have coverage in every window. The installed tiles use GEBCO, NOAA Coastal Relief Models, Copernicus GLO-90 and Copernicus GLO-30 only. The pack contains elevations and notices only. Its build prepares no charts. The manifest names the chart collections around the region, here NOAA, OSEA Japan and OSEA Australia, and these source records equal those of the [reviewed chart packs](../../chart-union-1038.md).

## Source review

* The [GEBCO 2026 grid](https://doi.org/10.5285/4f68d5c7-45eb-f999-e063-7086abc036fa) is resampled and blended under the [GEBCO grid terms](https://www.gebco.net/data-products/gridded-bathymetry/terms-of-use), read on December 22, 2026. The grid is in the public domain and may be adapted, with source acknowledgement and no suggestion of endorsement or official status. GEBCO states that it should not be used for navigation or safety at sea. Repeated GEBCO labels in the report preserve multiple contributions. Blended visual sea level cannot establish safe clearance.
* NOAA National Centers for Environmental Information (2023), [Coastal Relief Models](https://doi.org/10.25921/5ZN5-KN44). The provider reports a combined 2023 and 2025 edition label. The recorded [relief review](../../../december-source-review.md#regional-relief) covers these public NOAA data. NOAA provides no warranty. **Do not use for navigation.**
* The 2021 AWS inputs are Copernicus GLO-30 Public and GLO-90, including EGM2008 heights. The [public licences](https://dataspace.copernicus.eu/sites/default/files/media/files/2025-06/copernicus_contributing_mission_data_access_v2_cop_dem_licenses.pdf), read on December 22, 2026, grant distribution and adaptation with the adapted-product notices and liability sentences. The embedded [terrain credits](../../../../LICENSES/TERRAIN.md) carry both. The GLO-90 credit there omits the trademark sign, so the [release notices](../../../release-notices.md) supply the exact wording. The report contains no restricted Copernicus product or other elevation provider.
* The surrounding OSEA charts use the reviewed Japanese catalogue with SHA-256 `cca34205382fddef80ba24c7930f18d4bb5a66c50e67fcce270bda51614afbce` and Australian catalogue with SHA-256 `5eaa218caa1bfeaaa2d797cb3f9903fb6d67561ccff73803ae5755051366c89a`. The [depth source review](../../depth-sources-76.md) covers their depth inputs and binds these exact catalogues. The [shoreline review](../../shoreline-967.md) and [OSM and OSEA credits](../../../../LICENSES/OSEA-NOTICES.md) apply. The [OSM terms](https://www.openstreetmap.org/copyright) require credit and ODbL for adapted databases.
* The [NOAA ENC agreement](../../../../LICENSES/NOAA-ENC.txt) must be accepted before access. The manifest binds the reviewed agreement digest.

All embedded notice digests matched the repository files.

## Integrity and timing

The [report archive](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/51683620287/artifacts/17808749113) matched SHA-256 `926a5dda7d9923670f125b6c5ed6cfa479c5c428074bf75613b471423f44fe7f`. The generator checked the local volumes before staging. All uploaded assets matched the GitHub draft inventory by name, size and SHA-256.

| Asset | Bytes | SHA-256 |
| --- | ---: | --- |
| Manifest | 9,980 | `ca8dd65a6ac992cef14f6c6f6cbceb152e08856124d1efb543a65ee1d79286e1` |
| Volume 001 | 1,407,515,109 | `0f24c0ad63741f02e19289a897f3a75f7f0bde3633e0f3e6f53c2c053937438b` |

On hosted Linux amd64, acquisition took 114.68 seconds, input verification 101.64 seconds, composition 288.26 seconds and compression 13.08 seconds. Offline installation of 2,071,237,225 bytes took 18.36 seconds. Verification took 2.29 seconds and full offline decoding 9.61 seconds. Physical Raspberry Pi performance remains unmeasured.
