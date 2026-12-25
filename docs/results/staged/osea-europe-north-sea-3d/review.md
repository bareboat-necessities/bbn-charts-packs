# Netherlands, Germany and central waterways regional terrain

Reviewed on December 24, 2026 for the exact [manifest](osea-europe-north-sea-3d.manifest.json) from [regional job 159854650824](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/51710707595/job/159854650824). The [public catalogue](https://github.com/bareboat-necessities/bbn-charts-packs/releases/download/catalog-v1/catalog.json) determines availability.

## Coverage and installed data

The zoom 0 through 12 mask contains 34,233 tiles, including 24,897 at zoom 12. All thirteen counts and the tile index digest matched a separate calculation from the mask. The mask equals the `osea-europe-north-sea` chart coverage. The job's reader decoded all tiles offline. The [installed database report](installed.json) matches the manifest for all 13 source, edition and datum combinations, including blends. The [completion record](verified.txt) identifies this pack.

The pinned exporter planned 49,322 distinct input requests from 5,664 windows. It completed that request set and verified 27,264 registered regional inputs. Not all providers have coverage in every window. GEBCO source type identifiers were unavailable from the provider for 26 of the 26 logged GEBCO inputs. The generator treats these identifiers as optional metadata. They do not enter the elevations. The installed tiles use GEBCO, Copernicus GLO-90 and Copernicus GLO-30 only. The pack contains elevations and notices only. Its build prepares no charts. The manifest names the chart collections around the region, here OSEA Europe, and these source records equal those of the [reviewed chart packs](../../chart-union-1038.md).

## Source review

* The [GEBCO 2026 grid](https://doi.org/10.5285/4f68d5c7-45eb-f999-e063-7086abc036fa) is resampled and blended under the [GEBCO grid terms](https://www.gebco.net/data-products/gridded-bathymetry/terms-of-use), read on December 22, 2026. The grid is in the public domain and may be adapted, with source acknowledgement and no suggestion of endorsement or official status. GEBCO states that it should not be used for navigation or safety at sea. Repeated GEBCO labels in the report preserve multiple contributions. Blended visual sea level cannot establish safe clearance.
* The 2021 AWS inputs are Copernicus GLO-30 Public and GLO-90, including EGM2008 heights. The [public licences](https://dataspace.copernicus.eu/sites/default/files/media/files/2025-06/copernicus_contributing_mission_data_access_v2_cop_dem_licenses.pdf), read on December 22, 2026, grant distribution and adaptation with the adapted-product notices and liability sentences. The embedded [terrain credits](../../../../LICENSES/TERRAIN.md) carry both. The GLO-90 credit there omits the trademark sign, so the [release notices](../../../release-notices.md) supply the exact wording. The report contains no restricted Copernicus product or other elevation provider.
* The surrounding OSEA charts use the reviewed European catalogue with SHA-256 `ffd0c7f5ef7efdee1c501836795ee35771252deb6d7a0d27db0e3e2fe0784260`. The [depth source review](../../depth-sources-76.md) covers their depth inputs and binds this exact catalogue. The [shoreline review](../../shoreline-967.md) and [OSM and OSEA credits](../../../../LICENSES/OSEA-NOTICES.md) apply. The [OSM terms](https://www.openstreetmap.org/copyright) require credit and ODbL for adapted databases.
* No NOAA charts surround this region. The pack uses no NOAA relief.

All embedded notice digests matched the repository files.

## Integrity and timing

The [report archive](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/51710707595/artifacts/17818884113) matched SHA-256 `e0c3b8ddf0aa74bc33130fd5d98ef4d225566b02ffaf74b254738c34c83b1207`. The generator checked the local volumes before staging. All uploaded assets matched the GitHub draft inventory by name, size and SHA-256.

| Asset | Bytes | SHA-256 |
| --- | ---: | --- |
| Manifest | 7,449 | `f38e0e0abeb91d1af0033d4cc26f15dbb58703cfd8283064086b836b1e12dc6d` |
| Volume 001 | 49,563,444 | `9f9772d5d60b8b44dfad6a3e5de877c791f8ebd1bb654b4358c21602e8073cd6` |

On hosted Linux amd64, acquisition took 100.11 seconds, input verification 12.00 seconds, composition 25.51 seconds and compression 0.50 seconds. Offline installation of 69,652,092 bytes took 0.65 seconds. Verification took 0.13 seconds and full offline decoding 0.44 seconds. Physical Raspberry Pi performance remains unmeasured.
