# NOAA Gulf regional terrain

Reviewed on December 27, 2026 for the exact [manifest](noaa-gulf-3d.manifest.json) from [regional job 161241491998](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/52143094918/job/161241491998). See the [version 2 catalogue](https://github.com/bareboat-necessities/bbn-charts-packs/releases/download/catalog-v2/catalog.json) for availability.

## Coverage and installed data

The zoom 0 through 12 mask contains 65,622 tiles, including 48,285 at zoom 12. All thirteen counts and the tile index digest matched a separate calculation from the mask. The mask equals the `noaa-gulf` chart coverage. The job's reader decoded all tiles offline. The [installed database report](installed.json) matches the manifest for all 13 source, edition and datum combinations, including blends. The [completion record](verified.txt) identifies this pack.

The pinned exporter planned 73,988 distinct input requests from 8,417 windows. It completed that request set and verified 36,970 registered regional inputs. Not all providers have coverage in every window. The installed tiles use GEBCO, Copernicus GLO-90 and Copernicus GLO-30 only. The pack contains elevations and notices only. Its build prepares no charts. The manifest names the chart collections around the region, here NOAA, and these source records equal those of the [reviewed chart packs](../../chart-union-130.md).

The [routing data review](../../regional-terrain-staging.md#routing-data-review-december-27-2026) describes the checks. The [installed report](installed.json) is byte-identical to the previous report for this mask. The new manifest and input digest bind the current generator, regional catalogues and notices.

## Source review

* The [GEBCO 2026 grid](https://doi.org/10.5285/4f68d5c7-45eb-f999-e063-7086abc036fa) is resampled and blended under the [GEBCO grid terms](https://www.gebco.net/data-products/gridded-bathymetry/terms-of-use), read on December 22, 2026. The grid is in the public domain and may be adapted, with source acknowledgement and no suggestion of endorsement or official status. GEBCO states that it should not be used for navigation or safety at sea. Repeated GEBCO labels in the report preserve multiple contributions. Blended visual sea level cannot establish safe clearance.
* The 2021 AWS inputs are Copernicus GLO-30 Public and GLO-90, including EGM2008 heights. The [public licences](https://dataspace.copernicus.eu/sites/default/files/media/files/2025-06/copernicus_contributing_mission_data_access_v2_cop_dem_licenses.pdf), read on December 22, 2026, grant distribution and adaptation with the adapted-product notices and liability sentences. The embedded [terrain credits](../../../../LICENSES/TERRAIN.md) carry both. The GLO-90 credit there omits the trademark sign, so the [release notices](../../../release-notices.md) supply the exact wording. The report contains no restricted Copernicus product or other elevation provider.
* No OSEA charts surround this region.
* The [NOAA ENC agreement](../../../../LICENSES/NOAA-ENC.txt) must be accepted before access. The manifest binds the reviewed agreement digest.

All embedded notice digests matched the repository files.

## Integrity and timing

The [report archive](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/52143094918/artifacts/17995569184) matched SHA-256 `a3eff16211dad9827a0704b6597ab43b6acd6958220c978d43c7feacdee7ce16`. The generator checked local volumes before staging. The draft asset names, lengths and SHA-256 digests matched the report.

| Asset | Bytes | SHA-256 |
| --- | ---: | --- |
| Manifest | 7514 | `eea51682641e39736220f090a53812bab9fabf2dac2d9e2c2b4e5ac84b80e2b0` |
| noaa-gulf-3d.bbnpak.001 | 98105278 | `7f9b7128b26ef0ed494773f83d19d2340488898ac166d93303ecc9dc570b8c44` |

On hosted Linux amd64, acquisition took 650.96 seconds, input verification 46.10 seconds, composition 76.91 seconds and compression 1.41 seconds. Offline installation of 143325839 bytes took 1.44 seconds. Verification took 0.41 seconds and full offline decoding 1.51 seconds. Physical Raspberry Pi performance remains unmeasured.
