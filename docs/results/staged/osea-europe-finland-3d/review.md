# Finland, eastern Baltic, Russian lakes and White Sea regional terrain

Reviewed on December 25, 2026 for the exact [manifest](osea-europe-finland-3d.manifest.json) from [regional job 160315141930](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/51853602363/job/160315141930). See the [version 2 catalogue](https://github.com/bareboat-necessities/bbn-charts-packs/releases/download/catalog-v2/catalog.json) for availability.

## Coverage and installed data

The zoom 0 through 12 mask contains 279,154 tiles, including 207,863 at zoom 12. All thirteen counts and the tile index digest matched a separate calculation from the mask. The mask equals the `osea-europe-finland` chart coverage. The job's reader decoded all tiles offline. The [installed database report](installed.json) matches the manifest for all 14 source, edition and datum combinations, including blends. The [completion record](verified.txt) identifies this pack.

The pinned exporter planned 208,890 distinct input requests from 24,013 windows. It completed that request set and verified 131713 registered regional inputs. Not all providers have coverage in every window. The installed tiles use GEBCO, Copernicus GLO-90 and Copernicus GLO-30 only. The pack contains elevations and notices only. Its build prepares no charts. The manifest names the chart collections around the region, here OSEA Europe, and these source records equal those of the [reviewed chart packs](../../chart-union-1131.md).

The [version 2 review](../../regional-terrain-staging.md) describes the independent replay. The [installed report](installed.json) is byte-identical to the previous report for this mask. The new manifest and input digest bind the current generator, regional catalogues and notices.

## Source review

* The [GEBCO 2026 grid](https://doi.org/10.5285/4f68d5c7-45eb-f999-e063-7086abc036fa) is resampled and blended under the [GEBCO grid terms](https://www.gebco.net/data-products/gridded-bathymetry/terms-of-use), read on December 22, 2026. The grid is in the public domain and may be adapted, with source acknowledgement and no suggestion of endorsement or official status. GEBCO states that it should not be used for navigation or safety at sea. Repeated GEBCO labels in the report preserve multiple contributions. Blended visual sea level cannot establish safe clearance.
* The 2021 AWS inputs are Copernicus GLO-30 Public and GLO-90, including EGM2008 heights. The [public licences](https://dataspace.copernicus.eu/sites/default/files/media/files/2025-06/copernicus_contributing_mission_data_access_v2_cop_dem_licenses.pdf), read on December 22, 2026, grant distribution and adaptation with the adapted-product notices and liability sentences. The embedded [terrain credits](../../../../LICENSES/TERRAIN.md) carry both. The GLO-90 credit there omits the trademark sign, so the [release notices](../../../release-notices.md) supply the exact wording. The report contains no restricted Copernicus product or other elevation provider.
* The [version 7 catalogue review](../../chart-union-1131.md) identifies the surrounding OSEA charts. See the [survey review](../../depth-sources-76.md) and [OSEA credits](../../../../LICENSES/OSEA-NOTICES.md) for data licences, survey attribution and limitations. The [OSM terms](https://www.openstreetmap.org/copyright) require credit and ODbL for adapted databases.
* No NOAA charts surround this region. The pack uses no NOAA relief.

All embedded notice digests matched the repository files.

## Integrity and timing

The [report archive](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/51853602363/artifacts/17877514365) matched SHA-256 `33e522e5602043329df051db7961dfb2f8c37442109638255066d31f498eae59`. The generator checked local volumes before staging. The draft asset names, lengths and SHA-256 digests matched the report.

| Asset | Bytes | SHA-256 |
| --- | ---: | --- |
| Manifest | 7147 | `8075e6f3baacac724e4644c5a103a04532d38a29035855fcd57f87de9b9b0172` |
| osea-europe-finland-3d.bbnpak.001 | 360175491 | `dacdf0a16ba3924ba6fbd5f72f2cb8ede12bac3db2234180333cc052d3ace8d9` |

On hosted Linux amd64, acquisition took 286.28 seconds, input verification 198.87 seconds, composition 418.01 seconds and compression 4.80 seconds. Offline installation of 498471650 bytes took 2.24 seconds. Verification took 0.95 seconds and full offline decoding 5.94 seconds. Physical Raspberry Pi performance remains unmeasured.
