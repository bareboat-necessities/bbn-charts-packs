# NOAA Lakes and Rivers regional terrain

Reviewed on December 25, 2026 for the exact [manifest](noaa-lakes-rivers-3d.manifest.json) from [regional job 160315142025](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/51853602363/job/160315142025). See the [version 2 catalogue](https://github.com/bareboat-necessities/bbn-charts-packs/releases/download/catalog-v2/catalog.json) for availability.

## Coverage and installed data

The zoom 0 through 12 mask contains 155,712 tiles, including 115,065 at zoom 12. All thirteen counts and the tile index digest matched a separate calculation from the mask. The mask equals the `noaa-lakes-rivers` chart coverage. The job's reader decoded all tiles offline. The [installed database report](installed.json) matches the manifest for all 32 source, edition and datum combinations, including blends. The [completion record](verified.txt) identifies this pack.

The pinned exporter planned 164,897 distinct input requests from 17,728 windows. It completed that request set and verified 100592 registered regional inputs. Not all providers have coverage in every window. The installed tiles use GEBCO, NOAA Coastal Relief Models, Copernicus GLO-90 and Copernicus GLO-30 only. The pack contains elevations and notices only. Its build prepares no charts. The manifest names the chart collections around the region, here NOAA, and these source records equal those of the [reviewed chart packs](../../chart-union-1131.md).

The [version 2 review](../../regional-terrain-staging.md) describes the independent replay. The [installed report](installed.json) is byte-identical to the previous report for this mask. The new manifest and input digest bind the current generator, regional catalogues and notices.

## Source review

* The [GEBCO 2026 grid](https://doi.org/10.5285/4f68d5c7-45eb-f999-e063-7086abc036fa) is resampled and blended under the [GEBCO grid terms](https://www.gebco.net/data-products/gridded-bathymetry/terms-of-use), read on December 22, 2026. The grid is in the public domain and may be adapted, with source acknowledgement and no suggestion of endorsement or official status. GEBCO states that it should not be used for navigation or safety at sea. Repeated GEBCO labels in the report preserve multiple contributions. Blended visual sea level cannot establish safe clearance.
* NOAA National Centers for Environmental Information (2023), [Coastal Relief Models](https://doi.org/10.25921/5ZN5-KN44). The provider reports a combined 2023 and 2025 edition label. The recorded [relief review](../../../december-source-review.md#regional-relief) covers these public NOAA data. NOAA provides no warranty. **Do not use for navigation.**
* The 2021 AWS inputs are Copernicus GLO-30 Public and GLO-90, including EGM2008 heights. The [public licences](https://dataspace.copernicus.eu/sites/default/files/media/files/2025-06/copernicus_contributing_mission_data_access_v2_cop_dem_licenses.pdf), read on December 22, 2026, grant distribution and adaptation with the adapted-product notices and liability sentences. The embedded [terrain credits](../../../../LICENSES/TERRAIN.md) carry both. The GLO-90 credit there omits the trademark sign, so the [release notices](../../../release-notices.md) supply the exact wording. The report contains no restricted Copernicus product or other elevation provider.
* No OSEA charts surround this region.
* The [NOAA ENC agreement](../../../../LICENSES/NOAA-ENC.txt) must be accepted before access. The manifest binds the reviewed agreement digest.

All embedded notice digests matched the repository files.

## Integrity and timing

The [report archive](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/51853602363/artifacts/17876513055) matched SHA-256 `bc5bdfc1535fe53874898e1058b2ab36f7ff963654720dd00dd04a0cb35245c3`. The generator checked local volumes before staging. The draft asset names, lengths and SHA-256 digests matched the report.

| Asset | Bytes | SHA-256 |
| --- | ---: | --- |
| Manifest | 10088 | `b8962c8384881f24951c2b625af896d281eb07471bf503f6fc345bca02f1c9fa` |
| noaa-lakes-rivers-3d.bbnpak.001 | 234372918 | `990252481f09943ca7668fefe9362f495b8ca30dc6ad3715f9c76eaf33d0828c` |

On hosted Linux amd64, acquisition took 114.17 seconds, input verification 70.27 seconds, composition 142.99 seconds and compression 1.77 seconds. Offline installation of 331550489 bytes took 1.68 seconds. Verification took 0.48 seconds and full offline decoding 2.97 seconds. Physical Raspberry Pi performance remains unmeasured.
