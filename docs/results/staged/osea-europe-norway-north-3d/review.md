# Northern Norway, Iceland, East Greenland and the Barents Sea regional terrain

Reviewed on December 24, 2026 for the exact [manifest](osea-europe-norway-north-3d.manifest.json) from [regional job 159854650889](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/51710707595/job/159854650889). The [public catalogue](https://github.com/bareboat-necessities/bbn-charts-packs/releases/download/catalog-v1/catalog.json) determines availability.

## Coverage and installed data

The zoom 0 through 12 mask contains 704,710 tiles, including 525,837 at zoom 12. All thirteen counts and the tile index digest matched a separate calculation from the mask. The mask equals the `osea-europe-norway-north` chart coverage. The job's reader decoded all tiles offline. The [installed database report](installed.json) matches the manifest for all 15 source, edition and datum combinations, including blends. The [completion record](verified.txt) identifies this pack.

The pinned exporter planned 451,103 distinct input requests from 50,950 windows. It completed that request set and verified 173,208 registered regional inputs. Not all providers have coverage in every window. The installed tiles use GEBCO, Copernicus GLO-90 and Copernicus GLO-30 only. The pack contains elevations and notices only. Its build prepares no charts. The manifest names the chart collections around the region, here OSEA Europe, and these source records equal those of the [reviewed chart packs](../../chart-union-1038.md).

## Source review

* The [GEBCO 2026 grid](https://doi.org/10.5285/4f68d5c7-45eb-f999-e063-7086abc036fa) is resampled and blended under the [GEBCO grid terms](https://www.gebco.net/data-products/gridded-bathymetry/terms-of-use), read on December 22, 2026. The grid is in the public domain and may be adapted, with source acknowledgement and no suggestion of endorsement or official status. GEBCO states that it should not be used for navigation or safety at sea. Repeated GEBCO labels in the report preserve multiple contributions. Blended visual sea level cannot establish safe clearance.
* The 2021 AWS inputs are Copernicus GLO-30 Public and GLO-90, including EGM2008 heights. The [public licences](https://dataspace.copernicus.eu/sites/default/files/media/files/2025-06/copernicus_contributing_mission_data_access_v2_cop_dem_licenses.pdf), read on December 22, 2026, grant distribution and adaptation with the adapted-product notices and liability sentences. The embedded [terrain credits](../../../../LICENSES/TERRAIN.md) carry both. The GLO-90 credit there omits the trademark sign, so the [release notices](../../../release-notices.md) supply the exact wording. The report contains no restricted Copernicus product or other elevation provider.
* The surrounding OSEA charts use the reviewed European catalogue with SHA-256 `ffd0c7f5ef7efdee1c501836795ee35771252deb6d7a0d27db0e3e2fe0784260`. The [depth source review](../../depth-sources-76.md) covers their depth inputs and binds this exact catalogue. The [shoreline review](../../shoreline-967.md) and [OSM and OSEA credits](../../../../LICENSES/OSEA-NOTICES.md) apply. The [OSM terms](https://www.openstreetmap.org/copyright) require credit and ODbL for adapted databases.
* No NOAA charts surround this region. The pack uses no NOAA relief.

All embedded notice digests matched the repository files.

## Integrity and timing

The [report archive](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/51710707595/artifacts/17820218239) matched SHA-256 `a94fd19da8c1b4c86cbbb069d29eb3d5c4973e4f0d0ec18c0272ecc8541ec92a`. The generator checked the local volumes before staging. All uploaded assets matched the GitHub draft inventory by name, size and SHA-256.

| Asset | Bytes | SHA-256 |
| --- | ---: | --- |
| Manifest | 7,273 | `ebcc5e0c64d8130217bae895181799a18c6f0da939f193e627912549d82eb270` |
| Volume 001 | 743,563,526 | `aec760bf7ea4a0d3cb674e30ced83f38cb9a5d476410ec1d1d40745fd22aee75` |

On hosted Linux amd64, acquisition took 150.65 seconds, input verification 132.87 seconds, composition 363.44 seconds and compression 6.47 seconds. Offline installation of 1,058,443,665 bytes took 8.92 seconds. Verification took 1.43 seconds and full offline decoding 11.35 seconds. Physical Raspberry Pi performance remains unmeasured.
