# NOAA North regional terrain

Reviewed on December 24, 2026 for the exact [manifest](noaa-north-3d.manifest.json) from [regional job 159769619071](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/51683620287/job/159769619071). The [public catalogue](https://github.com/bareboat-necessities/bbn-charts-packs/releases/download/catalog-v1/catalog.json) determines availability.

## Coverage and installed data

The zoom 0 through 12 mask contains 2,187,602 tiles, including 1,637,296 at zoom 12. All thirteen counts and the tile index digest matched a separate calculation from the mask. The mask equals the `noaa-north` chart coverage. The job's reader decoded all tiles offline. The [installed database report](installed.json) matches the manifest for all 23 source, edition and datum combinations, including blends. The [completion record](verified.txt) identifies this pack.

The pinned exporter planned 1,135,163 distinct input requests from 116,405 windows. It completed that request set and verified 346,161 registered regional inputs. Not all providers have coverage in every window. The installed tiles use GEBCO, NOAA Coastal Relief Models, Copernicus GLO-90 and Copernicus GLO-30 only. The pack contains elevations and notices only. Its build prepares no charts. The manifest names the chart collections around the region, here NOAA and OSEA Japan, and these source records equal those of the [reviewed chart packs](../../chart-union-1038.md).

## Source review

* The [GEBCO 2026 grid](https://doi.org/10.5285/4f68d5c7-45eb-f999-e063-7086abc036fa) is resampled and blended under the [GEBCO grid terms](https://www.gebco.net/data-products/gridded-bathymetry/terms-of-use), read on December 22, 2026. The grid is in the public domain and may be adapted, with source acknowledgement and no suggestion of endorsement or official status. GEBCO states that it should not be used for navigation or safety at sea. Repeated GEBCO labels in the report preserve multiple contributions. Blended visual sea level cannot establish safe clearance.
* NOAA National Centers for Environmental Information (2023), [Coastal Relief Models](https://doi.org/10.25921/5ZN5-KN44). The provider reports a combined 2023 and 2025 edition label. The recorded [relief review](../../../december-source-review.md#regional-relief) covers these public NOAA data. NOAA provides no warranty. **Do not use for navigation.**
* The 2021 AWS inputs are Copernicus GLO-30 Public and GLO-90, including EGM2008 heights. The [public licences](https://dataspace.copernicus.eu/sites/default/files/media/files/2025-06/copernicus_contributing_mission_data_access_v2_cop_dem_licenses.pdf), read on December 22, 2026, grant distribution and adaptation with the adapted-product notices and liability sentences. The embedded [terrain credits](../../../../LICENSES/TERRAIN.md) carry both. The GLO-90 credit there omits the trademark sign, so the [release notices](../../../release-notices.md) supply the exact wording. The report contains no restricted Copernicus product or other elevation provider.
* The surrounding OSEA charts use the reviewed Japanese catalogue with SHA-256 `cca34205382fddef80ba24c7930f18d4bb5a66c50e67fcce270bda51614afbce`. The [depth source review](../../depth-sources-76.md) covers their depth inputs and binds this exact catalogue. The [shoreline review](../../shoreline-967.md) and [OSM and OSEA credits](../../../../LICENSES/OSEA-NOTICES.md) apply. The [OSM terms](https://www.openstreetmap.org/copyright) require credit and ODbL for adapted databases.
* The [NOAA ENC agreement](../../../../LICENSES/NOAA-ENC.txt) must be accepted before access. The manifest binds the reviewed agreement digest.

All embedded notice digests matched the repository files.

## Integrity and timing

The [report archive](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/51683620287/artifacts/17811956509) matched SHA-256 `331291643ed69a28fc62bf35b45be95a6786483d43b51b9d6237f785aaed2c57`. The generator checked the local volumes before staging. All uploaded assets matched the GitHub draft inventory by name, size and SHA-256.

| Asset | Bytes | SHA-256 |
| --- | ---: | --- |
| Manifest | 9,172 | `8fff11b674a5348e502a1f30c2b4f0a344c000b1614218254eeff88d43ebd4bf` |
| Volume 001 | 1,887,436,800 | `0594451d61212f1558f6488729935b13e562088db991fa99b1dccbb65e3a0337` |
| Volume 002 | 125,424,618 | `a409111378bfc45d43b5c5b896ba73e122dd4bdf4b1e2bb8289e2b50d233fd97` |

On hosted Linux amd64, acquisition took 556.34 seconds, input verification 457.06 seconds, composition 1,554.11 seconds and compression 31.48 seconds. Offline installation of 2,980,479,504 bytes took 16.08 seconds. Verification took 5.75 seconds and full offline decoding 42.96 seconds. Physical Raspberry Pi performance remains unmeasured.
