# NOAA East regional terrain

Reviewed on December 24, 2026 for the exact [manifest](noaa-east-3d.manifest.json) from [regional job 159769619058](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/51683620287/job/159769619058). The [public catalogue](https://github.com/bareboat-necessities/bbn-charts-packs/releases/download/catalog-v1/catalog.json) determines availability.

## Coverage and installed data

The zoom 0 through 12 mask contains 237,050 tiles, including 176,159 at zoom 12. All thirteen counts and the tile index digest matched a separate calculation from the mask. The mask equals the `noaa-east` chart coverage. The job's reader decoded all tiles offline. The [installed database report](installed.json) matches the manifest for all 39 source, edition and datum combinations, including blends. The [completion record](verified.txt) identifies this pack.

The pinned exporter planned 185,187 distinct input requests from 20,488 windows. It completed that request set and verified 66,179 registered regional inputs. Not all providers have coverage in every window. The installed tiles use GEBCO, NOAA Coastal Relief Models, Copernicus GLO-90 and Copernicus GLO-30 only. The pack contains elevations and notices only. Its build prepares no charts. The manifest names the chart collections around the region, here NOAA, and these source records equal those of the [reviewed chart packs](../../chart-union-1038.md).

## Source review

* The [GEBCO 2026 grid](https://doi.org/10.5285/4f68d5c7-45eb-f999-e063-7086abc036fa) is resampled and blended under the [GEBCO grid terms](https://www.gebco.net/data-products/gridded-bathymetry/terms-of-use), read on December 22, 2026. The grid is in the public domain and may be adapted, with source acknowledgement and no suggestion of endorsement or official status. GEBCO states that it should not be used for navigation or safety at sea. Repeated GEBCO labels in the report preserve multiple contributions. Blended visual sea level cannot establish safe clearance.
* NOAA National Centers for Environmental Information (2023), [Coastal Relief Models](https://doi.org/10.25921/5ZN5-KN44). The provider reports a combined 2023 and 2025 edition label. The recorded [relief review](../../../december-source-review.md#regional-relief) covers these public NOAA data. NOAA provides no warranty. **Do not use for navigation.** One layer keeps the provider's own Puerto Rico mean sea level label. The [volume 9 grid check](../../crm-967.md#full-archive-test-for-the-puerto-rico-window) matched a Puerto Rico crop cell by cell. That label is a visual reference and not a chart datum.
* The 2021 AWS inputs are Copernicus GLO-30 Public and GLO-90, including EGM2008 heights. The [public licences](https://dataspace.copernicus.eu/sites/default/files/media/files/2025-06/copernicus_contributing_mission_data_access_v2_cop_dem_licenses.pdf), read on December 22, 2026, grant distribution and adaptation with the adapted-product notices and liability sentences. The embedded [terrain credits](../../../../LICENSES/TERRAIN.md) carry both. The GLO-90 credit there omits the trademark sign, so the [release notices](../../../release-notices.md) supply the exact wording. The report contains no restricted Copernicus product or other elevation provider.
* No OSEA charts surround this region.
* The [NOAA ENC agreement](../../../../LICENSES/NOAA-ENC.txt) must be accepted before access. The manifest binds the reviewed agreement digest.

All embedded notice digests matched the repository files.

## Integrity and timing

The [report archive](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/51683620287/artifacts/17808717103) matched SHA-256 `5c108e52ae14fc918ab0b4fc9dda67b79c75f2efc7f9b583297b16e56fe21fae`. The generator checked the local volumes before staging. All uploaded assets matched the GitHub draft inventory by name, size and SHA-256.

| Asset | Bytes | SHA-256 |
| --- | ---: | --- |
| Manifest | 10,627 | `e12d6645bbc46810a88f0413ea23bd78b9176840a380aa8feb895d98745fb2a0` |
| Volume 001 | 392,504,547 | `91ee6a50848593e0c9681a958b22dd1de4ccec0682153f0b907dd0df35ebf8ad` |

On hosted Linux amd64, acquisition took 86.83 seconds, input verification 44.19 seconds, composition 105.92 seconds and compression 2.92 seconds. Offline installation of 585,746,076 bytes took 3.69 seconds. Verification took 0.78 seconds and full offline decoding 4.41 seconds. Physical Raspberry Pi performance remains unmeasured.
