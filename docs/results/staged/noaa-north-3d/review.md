# NOAA North regional terrain

Reviewed on December 24, 2026 for the exact [manifest](noaa-north-3d.manifest.json) from [regional job 159102610629](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/51483523398/job/159102610629). The [public catalogue](https://github.com/bareboat-necessities/bbn-charts-packs/releases/download/catalog-v1/catalog.json) determines availability.

## Coverage and installed data

The zoom 0 through 12 mask contains 2,187,602 tiles, including 1,637,296 at zoom 12. All thirteen counts and the tile index digest matched a separate calculation from the mask. The mask equals the `noaa-north` chart coverage. The job's reader decoded all tiles offline. The [installed database report](installed.json) matches the manifest for all 23 source, edition and datum combinations, including blends. The [completion record](verified.txt) identifies this pack.

The pinned exporter planned 1,135,163 distinct input requests from 116,405 windows. It completed that request set and verified 398,737 registered regional inputs. Not all providers have coverage in every window. The installed tiles use GEBCO, NOAA Coastal Relief Models, Copernicus GLO-90 and Copernicus GLO-30 only. All 4,189 prepared chart identities and revision fingerprints, 2,556 NOAA and 1,633 OSEA Japan, matched the installed inventories in the [chart validation reports](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/51474400711). All source records equal those of the [reviewed chart packs](../../chart-union-1038.md).

## Source review

* The [GEBCO 2026 grid](https://doi.org/10.5285/4f68d5c7-45eb-f999-e063-7086abc036fa) is resampled and blended under the [GEBCO grid terms](https://www.gebco.net/data-products/gridded-bathymetry/terms-of-use), read on December 22, 2026. The grid is in the public domain and may be adapted, with source acknowledgement and no suggestion of endorsement or official status. GEBCO states that it should not be used for navigation or safety at sea. Repeated GEBCO labels in the report preserve multiple contributions. Blended visual sea level cannot establish safe clearance.
* NOAA National Centers for Environmental Information (2023), [Coastal Relief Models](https://doi.org/10.25921/5ZN5-KN44). The provider reports a combined 2023 and 2025 edition label. The recorded [relief review](../../../december-source-review.md#regional-relief) covers these public NOAA data. NOAA provides no warranty. **Do not use for navigation.**
* The 2021 AWS inputs are Copernicus GLO-30 Public and GLO-90, including EGM2008 heights. The [public licences](https://dataspace.copernicus.eu/sites/default/files/media/files/2025-06/copernicus_contributing_mission_data_access_v2_cop_dem_licenses.pdf), read on December 22, 2026, grant distribution and adaptation with the adapted-product notices and liability sentences. The embedded [terrain credits](../../../../LICENSES/TERRAIN.md) carry both. The GLO-90 credit there omits the trademark sign, so the [release notices](../../../release-notices.md) supply the exact wording. The report contains no restricted Copernicus product or other elevation provider.
* The overlapping OSEA charts use the reviewed Japanese catalogue with SHA-256 `a1b51d4816ddd6c36b0ec4ea4adef273071ca7021c9e42f514c9fb064c6b5baa`. The [depth source review](../../depth-sources-76.md) covers their depth inputs and binds this exact catalogue. The [shoreline review](../../shoreline-967.md) and [OSM and OSEA credits](../../../../LICENSES/OSEA-NOTICES.md) apply. The [OSM terms](https://www.openstreetmap.org/copyright) require credit and ODbL for adapted databases.
* The [NOAA ENC agreement](../../../../LICENSES/NOAA-ENC.txt) must be accepted before access. The manifest binds the reviewed agreement digest.

All embedded notice digests matched the repository files.

## Integrity and timing

The [report archive](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/51483523398/artifacts/17744899479) matched SHA-256 `94dc4fc7594d777a5ddf7fd357d0224bcd7c6fd7d90f2066266db77a977dcdf8`. The generator checked the local volumes before staging. All uploaded assets matched the GitHub draft inventory by name, size and SHA-256.

| Asset | Bytes | SHA-256 |
| --- | ---: | --- |
| Manifest | 9,272 | `ba240a027f4ec7ae2cddf6467466315a4c12726d9480a38ac2dbe128f6350f2a` |
| Volume 001 | 1,887,436,800 | `3f82684ca7782afe46b6fd178f82f3fec1e8410ae8a28ced1c191aa37c9d462d` |
| Volume 002 | 124,644,712 | `c96380113f2d094ec908e4e81479774717be15bae9623ed3686d47cf6f11dd09` |

On hosted Linux amd64, acquisition took 7,535.39 seconds, input verification 994.22 seconds, composition 9,063.77 seconds and compression 28.77 seconds. Offline installation of 2,981,646,864 bytes took 9.43 seconds. Verification took 5.53 seconds and full offline decoding 43.38 seconds. Physical Raspberry Pi performance remains unmeasured.
