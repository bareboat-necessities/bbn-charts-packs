# NOAA Pacific regional terrain

Reviewed on December 24, 2026 for the exact [manifest](noaa-pacific-3d.manifest.json) from [regional job 159102610819](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/51483523398/job/159102610819). The [public catalogue](https://github.com/bareboat-necessities/bbn-charts-packs/releases/download/catalog-v1/catalog.json) determines availability.

## Coverage and installed data

The zoom 0 through 12 mask contains 823,450 tiles, including 613,472 at zoom 12. All thirteen counts and the tile index digest matched a separate calculation from the mask. The mask equals the `noaa-pacific` chart coverage. The job's reader decoded all tiles offline. The [installed database report](installed.json) matches the manifest for all 27 source, edition and datum combinations, including blends. The [completion record](verified.txt) identifies this pack.

The pinned exporter planned 553,079 distinct input requests from 57,209 windows. It completed that request set and verified 123,341 registered regional inputs. Not all providers have coverage in every window. The installed tiles use GEBCO, NOAA Coastal Relief Models, Copernicus GLO-90 and Copernicus GLO-30 only. All 4,450 prepared chart identities and revision fingerprints, 2,556 NOAA and 1,894 OSEA Japan and Australia, matched the installed inventories in the [chart validation reports](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/51474400711). All source records equal those of the [reviewed chart packs](../../chart-union-1038.md).

## Source review

* The [GEBCO 2026 grid](https://doi.org/10.5285/4f68d5c7-45eb-f999-e063-7086abc036fa) is resampled and blended under the [GEBCO grid terms](https://www.gebco.net/data-products/gridded-bathymetry/terms-of-use), read on December 22, 2026. The grid is in the public domain and may be adapted, with source acknowledgement and no suggestion of endorsement or official status. GEBCO states that it should not be used for navigation or safety at sea. Repeated GEBCO labels in the report preserve multiple contributions. Blended visual sea level cannot establish safe clearance.
* NOAA National Centers for Environmental Information (2023), [Coastal Relief Models](https://doi.org/10.25921/5ZN5-KN44). The provider reports a combined 2023 and 2025 edition label. The recorded [relief review](../../../december-source-review.md#regional-relief) covers these public NOAA data. NOAA provides no warranty. **Do not use for navigation.**
* The 2021 AWS inputs are Copernicus GLO-30 Public and GLO-90, including EGM2008 heights. The [public licences](https://dataspace.copernicus.eu/sites/default/files/media/files/2025-06/copernicus_contributing_mission_data_access_v2_cop_dem_licenses.pdf), read on December 22, 2026, grant distribution and adaptation with the adapted-product notices and liability sentences. The embedded [terrain credits](../../../../LICENSES/TERRAIN.md) carry both. The GLO-90 credit there omits the trademark sign, so the [release notices](../../../release-notices.md) supply the exact wording. The report contains no restricted Copernicus product or other elevation provider.
* The overlapping OSEA charts use the reviewed Japanese catalogue with SHA-256 `a1b51d4816ddd6c36b0ec4ea4adef273071ca7021c9e42f514c9fb064c6b5baa` and Australian catalogue with SHA-256 `37f41a1b52fbecfe53750e908d4997ca5ff19ef22fff47a8fb52c21bd669ba1c`. The [depth source review](../../depth-sources-76.md) covers their depth inputs and binds these exact catalogues. The [shoreline review](../../shoreline-967.md) and [OSM and OSEA credits](../../../../LICENSES/OSEA-NOTICES.md) apply. The [OSM terms](https://www.openstreetmap.org/copyright) require credit and ODbL for adapted databases.
* The [NOAA ENC agreement](../../../../LICENSES/NOAA-ENC.txt) must be accepted before access. The manifest binds the reviewed agreement digest.

All embedded notice digests matched the repository files.

## Integrity and timing

The [report archive](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/51483523398/artifacts/17731195371) matched SHA-256 `44a97fe607523457a854b43d250cd7c8e78a4a8d8883187745a75e9eb1208223`. The generator checked the local volumes before staging. All uploaded assets matched the GitHub draft inventory by name, size and SHA-256.

| Asset | Bytes | SHA-256 |
| --- | ---: | --- |
| Manifest | 10,080 | `24072898e3d48a5714785d5cdb8518c606e85aa73b801a732ddcd6b34ca53b65` |
| Volume 001 | 1,407,213,559 | `fd1280fad6309ed19bd5364341ee41fb9ef235ccec6ec9c411323fb1799e908f` |

On hosted Linux amd64, acquisition took 1,586.42 seconds, input verification 167.32 seconds, composition 1,555.87 seconds and compression 11.62 seconds. Offline installation of 2,071,134,825 bytes took 5.99 seconds. Verification took 2.39 seconds and full offline decoding 9.94 seconds. Physical Raspberry Pi performance remains unmeasured.
