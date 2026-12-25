# NOAA Gulf regional terrain

Reviewed on December 25, 2026 for the exact [manifest](noaa-gulf-3d.manifest.json) from [regional job 160315141930](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/51853602363/job/160315141930). See the [version 2 catalogue](https://github.com/bareboat-necessities/bbn-charts-packs/releases/download/catalog-v2/catalog.json) for availability.

## Coverage and installed data

The zoom 0 through 12 mask contains 65,622 tiles, including 48,285 at zoom 12. All thirteen counts and the tile index digest matched a separate calculation from the mask. The mask equals the `noaa-gulf` chart coverage. The job's reader decoded all tiles offline. The [installed database report](installed.json) matches the manifest for all 13 source, edition and datum combinations, including blends. The [completion record](verified.txt) identifies this pack.

The pinned exporter planned 73,988 distinct input requests from 8,417 windows. It completed that request set and verified 36970 registered regional inputs. Not all providers have coverage in every window. The installed tiles use GEBCO, Copernicus GLO-90 and Copernicus GLO-30 only. The pack contains elevations and notices only. Its build prepares no charts. The manifest names the chart collections around the region, here NOAA, and these source records equal those of the [reviewed chart packs](../../chart-union-1131.md).

The [version 2 review](../../regional-terrain-staging.md) describes the independent replay. The [installed report](installed.json) is byte-identical to the previous report for this mask. The new manifest and input digest bind the current generator, regional catalogues and notices.

## Source review

* The [GEBCO 2026 grid](https://doi.org/10.5285/4f68d5c7-45eb-f999-e063-7086abc036fa) is resampled and blended under the [GEBCO grid terms](https://www.gebco.net/data-products/gridded-bathymetry/terms-of-use), read on December 22, 2026. The grid is in the public domain and may be adapted, with source acknowledgement and no suggestion of endorsement or official status. GEBCO states that it should not be used for navigation or safety at sea. Repeated GEBCO labels in the report preserve multiple contributions. Blended visual sea level cannot establish safe clearance.
* The 2021 AWS inputs are Copernicus GLO-30 Public and GLO-90, including EGM2008 heights. The [public licences](https://dataspace.copernicus.eu/sites/default/files/media/files/2025-06/copernicus_contributing_mission_data_access_v2_cop_dem_licenses.pdf), read on December 22, 2026, grant distribution and adaptation with the adapted-product notices and liability sentences. The embedded [terrain credits](../../../../LICENSES/TERRAIN.md) carry both. The GLO-90 credit there omits the trademark sign, so the [release notices](../../../release-notices.md) supply the exact wording. The report contains no restricted Copernicus product or other elevation provider.
* No OSEA charts surround this region.
* The [NOAA ENC agreement](../../../../LICENSES/NOAA-ENC.txt) must be accepted before access. The manifest binds the reviewed agreement digest.

All embedded notice digests matched the repository files.

## Integrity and timing

The [report archive](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/51853602363/artifacts/17877514365) matched SHA-256 `33e522e5602043329df051db7961dfb2f8c37442109638255066d31f498eae59`. The generator checked local volumes before staging. The draft asset names, lengths and SHA-256 digests matched the report.

| Asset | Bytes | SHA-256 |
| --- | ---: | --- |
| Manifest | 7514 | `445f5b72ba85b6686f689609f4346c9e313e792c64246952520ec7d5defc96ec` |
| noaa-gulf-3d.bbnpak.001 | 98106297 | `41afc01d8d6dee010811cba6987b530ebe98cbdea193d7a617d00b464c48975e` |

On hosted Linux amd64, acquisition took 69.36 seconds, input verification 36.38 seconds, composition 67.33 seconds and compression 1.20 seconds. Offline installation of 143342223 bytes took 0.42 seconds. Verification took 0.32 seconds and full offline decoding 1.43 seconds. Physical Raspberry Pi performance remains unmeasured.
