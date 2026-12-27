# Netherlands, Germany and central waterways regional terrain

Reviewed on December 27, 2026 for the exact [manifest](osea-europe-north-sea-3d.manifest.json) from [regional job 161241492019](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/52143094918/job/161241492019). See the [version 2 catalogue](https://github.com/bareboat-necessities/bbn-charts-packs/releases/download/catalog-v2/catalog.json) for availability.

## Coverage and installed data

The zoom 0 through 12 mask contains 34,233 tiles, including 24,897 at zoom 12. All thirteen counts and the tile index digest matched a separate calculation from the mask. The mask equals the `osea-europe-north-sea` chart coverage. The job's reader decoded all tiles offline. The [installed database report](installed.json) matches the manifest for all 13 source, edition and datum combinations, including blends. The [completion record](verified.txt) identifies this pack.

The pinned exporter planned 49,322 distinct input requests from 5,664 windows. It completed that request set and verified 27,264 registered regional inputs. Not all providers have coverage in every window. GEBCO source type identifiers were unavailable from the provider for 29 of the 29 logged GEBCO inputs. The generator treats these identifiers as optional metadata. They do not enter the elevations. The installed tiles use GEBCO, Copernicus GLO-90 and Copernicus GLO-30 only. The pack contains elevations and notices only. Its build prepares no charts. The manifest names the chart collections around the region, here OSEA Europe, and these source records equal those of the [reviewed chart packs](../../chart-union-130.md).

The [routing data review](../../regional-terrain-staging.md#routing-data-review-december-27-2026) describes the checks. The [installed report](installed.json) is byte-identical to the previous report for this mask. The new manifest and input digest bind the current generator, regional catalogues and notices.

## Source review

* The [GEBCO 2026 grid](https://doi.org/10.5285/4f68d5c7-45eb-f999-e063-7086abc036fa) is resampled and blended under the [GEBCO grid terms](https://www.gebco.net/data-products/gridded-bathymetry/terms-of-use), read on December 22, 2026. The grid is in the public domain and may be adapted, with source acknowledgement and no suggestion of endorsement or official status. GEBCO states that it should not be used for navigation or safety at sea. Repeated GEBCO labels in the report preserve multiple contributions. Blended visual sea level cannot establish safe clearance.
* The 2021 AWS inputs are Copernicus GLO-30 Public and GLO-90, including EGM2008 heights. The [public licences](https://dataspace.copernicus.eu/sites/default/files/media/files/2025-06/copernicus_contributing_mission_data_access_v2_cop_dem_licenses.pdf), read on December 22, 2026, grant distribution and adaptation with the adapted-product notices and liability sentences. The embedded [terrain credits](../../../../LICENSES/TERRAIN.md) carry both. The GLO-90 credit there omits the trademark sign, so the [release notices](../../../release-notices.md) supply the exact wording. The report contains no restricted Copernicus product or other elevation provider.
* The [version 7 catalogue review](../../chart-union-130.md) identifies the surrounding OSEA charts. See the [survey review](../../depth-sources-76.md) and [OSEA credits](../../../../LICENSES/OSEA-NOTICES.md) for data licences, survey attribution and limitations. The [OSM terms](https://www.openstreetmap.org/copyright) require credit and ODbL for adapted databases.
* No NOAA charts surround this region. The pack uses no NOAA relief.

All embedded notice digests matched the repository files.

## Integrity and timing

The [report archive](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/52143094918/artifacts/17991508496) matched SHA-256 `16881787b8e37ade75bf88c2629c94ace52f2115284edd9e33ef732de13269f4`. The generator checked local volumes before staging. The draft asset names, lengths and SHA-256 digests matched the report.

| Asset | Bytes | SHA-256 |
| --- | ---: | --- |
| Manifest | 7452 | `003da269ad29a5d7d276e7afa6d684090ed9bd3220ee9f9f56987f5cd8142e6a` |
| osea-europe-north-sea-3d.bbnpak.001 | 49562161 | `3f6bf51a28101928aa6feae8613e8bc88b65c4aefb2282f59d8e4900c6ba5c65` |

On hosted Linux amd64, acquisition took 195.30 seconds, input verification 20.54 seconds, composition 25.62 seconds and compression 0.38 seconds. Offline installation of 69647996 bytes took 0.18 seconds. Verification took 0.14 seconds and full offline decoding 0.66 seconds. Physical Raspberry Pi performance remains unmeasured.
