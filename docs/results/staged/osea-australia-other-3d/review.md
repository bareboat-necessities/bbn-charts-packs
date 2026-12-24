# Surrounding waters and territories regional terrain

Reviewed on December 24, 2026 for the exact [manifest](osea-australia-other-3d.manifest.json) from [regional job 159102610665](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/51483523398/job/159102610665). The [public catalogue](https://github.com/bareboat-necessities/bbn-charts-packs/releases/download/catalog-v1/catalog.json) determines availability.

## Coverage and installed data

The zoom 0 through 12 mask contains 993,670 tiles, including 740,973 at zoom 12. All thirteen counts and the tile index digest matched a separate calculation from the mask. The mask equals the `osea-australia-other` chart coverage. The job's reader decoded all tiles offline. The [installed database report](installed.json) matches the manifest for all 15 source, edition and datum combinations, including blends. The [completion record](verified.txt) identifies this pack.

The pinned exporter planned 637,790 distinct input requests from 64,547 windows. It completed that request set and verified 155,807 registered regional inputs. Not all providers have coverage in every window. The installed tiles use GEBCO, Copernicus GLO-90 and Copernicus GLO-30 only. All 4,026 prepared chart identities and revision fingerprints, 444 NOAA and 3,582 OSEA Australia, matched the installed inventories in the [chart validation reports](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/51474400711). All source records equal those of the [reviewed chart packs](../../chart-union-1038.md).

## Source review

* The [GEBCO 2026 grid](https://doi.org/10.5285/4f68d5c7-45eb-f999-e063-7086abc036fa) is resampled and blended under the [GEBCO grid terms](https://www.gebco.net/data-products/gridded-bathymetry/terms-of-use), read on December 22, 2026. The grid is in the public domain and may be adapted, with source acknowledgement and no suggestion of endorsement or official status. GEBCO states that it should not be used for navigation or safety at sea. Repeated GEBCO labels in the report preserve multiple contributions. Blended visual sea level cannot establish safe clearance.
* The 2021 AWS inputs are Copernicus GLO-30 Public and GLO-90, including EGM2008 heights. The [public licences](https://dataspace.copernicus.eu/sites/default/files/media/files/2025-06/copernicus_contributing_mission_data_access_v2_cop_dem_licenses.pdf), read on December 22, 2026, grant distribution and adaptation with the adapted-product notices and liability sentences. The embedded [terrain credits](../../../../LICENSES/TERRAIN.md) carry both. The GLO-90 credit there omits the trademark sign, so the [release notices](../../../release-notices.md) supply the exact wording. The report contains no restricted Copernicus product or other elevation provider.
* The overlapping OSEA charts use the reviewed Australian catalogue with SHA-256 `37f41a1b52fbecfe53750e908d4997ca5ff19ef22fff47a8fb52c21bd669ba1c`. The [depth source review](../../depth-sources-76.md) covers their depth inputs and binds this exact catalogue. The [shoreline review](../../shoreline-967.md) and [OSM and OSEA credits](../../../../LICENSES/OSEA-NOTICES.md) apply. The [OSM terms](https://www.openstreetmap.org/copyright) require credit and ODbL for adapted databases.
* The [NOAA ENC agreement](../../../../LICENSES/NOAA-ENC.txt) must be accepted before access. The manifest binds the reviewed agreement digest.

All embedded notice digests matched the repository files.

## Integrity and timing

The [report archive](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/51483523398/artifacts/17732559843) matched SHA-256 `441f751daba657093fd77a3514696195b8ad9bb7ee178fa9b4034c25d53d0d2c`. The generator checked the local volumes before staging. All uploaded assets matched the GitHub draft inventory by name, size and SHA-256.

| Asset | Bytes | SHA-256 |
| --- | ---: | --- |
| Manifest | 8,365 | `ae8322bd62828a6bbfc2b7752e5088ed7c06db81d9cd41d11e8e0b83728ebe79` |
| Volume 001 | 1,607,987,133 | `a5cf0aa0d77b5b3cbfda112330dfa68a5bd3623af992a21da1b3f13f125a4569` |

On hosted Linux amd64, acquisition took 3,555.13 seconds, input verification 270.86 seconds, composition 3,018.08 seconds and compression 78.53 seconds. Offline installation of 2,362,330,404 bytes took 8.38 seconds. Verification took 3.74 seconds and full offline decoding 21.00 seconds. Physical Raspberry Pi performance remains unmeasured.
