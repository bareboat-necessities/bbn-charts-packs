# Japan and surrounding waters regional terrain

Reviewed on December 24, 2026 for the exact [manifest](osea-japan-3d.manifest.json) from [regional job 159769619097](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/51683620287/job/159769619097). The [public catalogue](https://github.com/bareboat-necessities/bbn-charts-packs/releases/download/catalog-v1/catalog.json) determines availability.

## Coverage and installed data

The zoom 0 through 12 mask contains 475,542 tiles, including 354,835 at zoom 12. All thirteen counts and the tile index digest matched a separate calculation from the mask. The mask equals the `osea-japan` chart coverage. The job's reader decoded all tiles offline. The [installed database report](installed.json) matches the manifest for all 14 source, edition and datum combinations, including blends. The [completion record](verified.txt) identifies this pack.

The pinned exporter planned 297,693 distinct input requests from 33,236 windows. It completed that request set and verified 110,071 registered regional inputs. Not all providers have coverage in every window. The installed tiles use GEBCO, Copernicus GLO-90 and Copernicus GLO-30 only. The pack contains elevations and notices only. Its build prepares no charts. The manifest names the chart collections around the region, here NOAA and OSEA Japan, and these source records equal those of the [reviewed chart packs](../../chart-union-1038.md).

## Source review

* The [GEBCO 2026 grid](https://doi.org/10.5285/4f68d5c7-45eb-f999-e063-7086abc036fa) is resampled and blended under the [GEBCO grid terms](https://www.gebco.net/data-products/gridded-bathymetry/terms-of-use), read on December 22, 2026. The grid is in the public domain and may be adapted, with source acknowledgement and no suggestion of endorsement or official status. GEBCO states that it should not be used for navigation or safety at sea. Repeated GEBCO labels in the report preserve multiple contributions. Blended visual sea level cannot establish safe clearance.
* The 2021 AWS inputs are Copernicus GLO-30 Public and GLO-90, including EGM2008 heights. The [public licences](https://dataspace.copernicus.eu/sites/default/files/media/files/2025-06/copernicus_contributing_mission_data_access_v2_cop_dem_licenses.pdf), read on December 22, 2026, grant distribution and adaptation with the adapted-product notices and liability sentences. The embedded [terrain credits](../../../../LICENSES/TERRAIN.md) carry both. The GLO-90 credit there omits the trademark sign, so the [release notices](../../../release-notices.md) supply the exact wording. The report contains no restricted Copernicus product or other elevation provider.
* The surrounding OSEA charts use the reviewed Japanese catalogue with SHA-256 `cca34205382fddef80ba24c7930f18d4bb5a66c50e67fcce270bda51614afbce`. The [depth source review](../../depth-sources-76.md) covers their depth inputs and binds this exact catalogue. The [shoreline review](../../shoreline-967.md) and [OSM and OSEA credits](../../../../LICENSES/OSEA-NOTICES.md) apply. The [OSM terms](https://www.openstreetmap.org/copyright) require credit and ODbL for adapted databases.
* The [NOAA ENC agreement](../../../../LICENSES/NOAA-ENC.txt) must be accepted before access. The manifest binds the reviewed agreement digest.

All embedded notice digests matched the repository files.

## Integrity and timing

The [report archive](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/51683620287/artifacts/17809866811) matched SHA-256 `3503c12d1a6ed87e078a21c7b625be16dd64a99d1a910162f49b173bea5448c4`. The generator checked the local volumes before staging. All uploaded assets matched the GitHub draft inventory by name, size and SHA-256.

| Asset | Bytes | SHA-256 |
| --- | ---: | --- |
| Manifest | 7,841 | `1721962408c92634b08da6b10655d349114f8ad8f94fa6b3ccaa9b5a41462260` |
| Volume 001 | 794,220,618 | `d50f66a65ba81b98a2e98daa0c4f0ccd3f5852c3838655c89e8ef9052cd3ca38` |

On hosted Linux amd64, acquisition took 141.32 seconds, input verification 118.37 seconds, composition 297.98 seconds and compression 6.69 seconds. Offline installation of 1,209,138,961 bytes took 8.69 seconds. Verification took 1.69 seconds and full offline decoding 8.80 seconds. Physical Raspberry Pi performance remains unmeasured.
