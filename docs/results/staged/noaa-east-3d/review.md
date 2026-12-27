# NOAA East regional terrain

Reviewed on December 27, 2026 for the exact [manifest](noaa-east-3d.manifest.json) from [regional job 161241491998](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/52143094918/job/161241491998). See the [version 2 catalogue](https://github.com/bareboat-necessities/bbn-charts-packs/releases/download/catalog-v2/catalog.json) for availability.

## Coverage and installed data

The zoom 0 through 12 mask contains 237,050 tiles, including 176,159 at zoom 12. All thirteen counts and the tile index digest matched a separate calculation from the mask. The mask equals the `noaa-east` chart coverage. The job's reader decoded all tiles offline. The [installed database report](installed.json) matches the manifest for all 39 source, edition and datum combinations, including blends. The [completion record](verified.txt) identifies this pack.

The pinned exporter planned 185,187 distinct input requests from 20,488 windows. It completed that request set and verified 66,179 registered regional inputs. Not all providers have coverage in every window. The installed tiles use GEBCO, NOAA Coastal Relief Models, Copernicus GLO-90 and Copernicus GLO-30 only. The pack contains elevations and notices only. Its build prepares no charts. The manifest names the chart collections around the region, here NOAA, and these source records equal those of the [reviewed chart packs](../../chart-union-130.md).

The [routing data review](../../regional-terrain-staging.md#routing-data-review-december-27-2026) describes the checks. The [installed report](installed.json) is byte-identical to the previous report for this mask. The new manifest and input digest bind the current generator, regional catalogues and notices.

## Source review

* The [GEBCO 2026 grid](https://doi.org/10.5285/4f68d5c7-45eb-f999-e063-7086abc036fa) is resampled and blended under the [GEBCO grid terms](https://www.gebco.net/data-products/gridded-bathymetry/terms-of-use), read on December 22, 2026. The grid is in the public domain and may be adapted, with source acknowledgement and no suggestion of endorsement or official status. GEBCO states that it should not be used for navigation or safety at sea. Repeated GEBCO labels in the report preserve multiple contributions. Blended visual sea level cannot establish safe clearance.
* NOAA National Centers for Environmental Information (2023), [Coastal Relief Models](https://doi.org/10.25921/5ZN5-KN44). The provider reports a combined 2023 and 2025 edition label. The recorded [relief review](../../../december-source-review.md#regional-relief) covers these public NOAA data. NOAA provides no warranty. **Do not use for navigation.** One layer keeps the provider's own Puerto Rico mean sea level label. The [volume 9 grid check](../../crm-967.md#full-archive-test-for-the-puerto-rico-window) matched a Puerto Rico crop cell by cell. That label is a visual reference and not a chart datum.
* The 2021 AWS inputs are Copernicus GLO-30 Public and GLO-90, including EGM2008 heights. The [public licences](https://dataspace.copernicus.eu/sites/default/files/media/files/2025-06/copernicus_contributing_mission_data_access_v2_cop_dem_licenses.pdf), read on December 22, 2026, grant distribution and adaptation with the adapted-product notices and liability sentences. The embedded [terrain credits](../../../../LICENSES/TERRAIN.md) carry both. The GLO-90 credit there omits the trademark sign, so the [release notices](../../../release-notices.md) supply the exact wording. The report contains no restricted Copernicus product or other elevation provider.
* No OSEA charts surround this region.
* The [NOAA ENC agreement](../../../../LICENSES/NOAA-ENC.txt) must be accepted before access. The manifest binds the reviewed agreement digest.

All embedded notice digests matched the repository files.

## Integrity and timing

The [report archive](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/52143094918/artifacts/17995569184) matched SHA-256 `a3eff16211dad9827a0704b6597ab43b6acd6958220c978d43c7feacdee7ce16`. The generator checked local volumes before staging. The draft asset names, lengths and SHA-256 digests matched the report.

| Asset | Bytes | SHA-256 |
| --- | ---: | --- |
| Manifest | 10627 | `5501c217b0d94bc207d3152708ae191a42b37738744fb2de674b89aa2bf5acbb` |
| noaa-east-3d.bbnpak.001 | 392510047 | `27d6f1983beaffa02643cb8a5dd6bcfceaf1d88ebb98e2305d8347bd129a5e94` |

On hosted Linux amd64, acquisition took 971.33 seconds, input verification 90.16 seconds, composition 192.00 seconds and compression 5.45 seconds. Offline installation of 585803420 bytes took 4.27 seconds. Verification took 1.27 seconds and full offline decoding 5.35 seconds. Physical Raspberry Pi performance remains unmeasured.
