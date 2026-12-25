# NOAA West regional terrain

Reviewed on December 25, 2026 for the exact [manifest](noaa-west-3d.manifest.json) from [regional job 160315142064](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/51853602363/job/160315142064). See the [version 2 catalogue](https://github.com/bareboat-necessities/bbn-charts-packs/releases/download/catalog-v2/catalog.json) for availability.

## Coverage and installed data

The zoom 0 through 12 mask contains 171,332 tiles, including 127,171 at zoom 12. All thirteen counts and the tile index digest matched a separate calculation from the mask. The mask equals the `noaa-west` chart coverage. The job's reader decoded all tiles offline. The [installed database report](installed.json) matches the manifest for all 34 source, edition and datum combinations, including blends. The [completion record](verified.txt) identifies this pack.

The pinned exporter planned 140,426 distinct input requests from 15,128 windows. It completed that request set and verified 51002 registered regional inputs. Not all providers have coverage in every window. The installed tiles use GEBCO, NOAA Coastal Relief Models, Copernicus GLO-90 and Copernicus GLO-30 only. The pack contains elevations and notices only. Its build prepares no charts. The manifest names the chart collections around the region, here NOAA, and these source records equal those of the [reviewed chart packs](../../chart-union-1131.md).

The [version 2 review](../../regional-terrain-staging.md) describes the independent replay. The [installed report](installed.json) is byte-identical to the previous report for this mask. The new manifest and input digest bind the current generator, regional catalogues and notices.

## Source review

* The [GEBCO 2026 grid](https://doi.org/10.5285/4f68d5c7-45eb-f999-e063-7086abc036fa) is resampled and blended under the [GEBCO grid terms](https://www.gebco.net/data-products/gridded-bathymetry/terms-of-use), read on December 22, 2026. The grid is in the public domain and may be adapted, with source acknowledgement and no suggestion of endorsement or official status. GEBCO states that it should not be used for navigation or safety at sea. Repeated GEBCO labels in the report preserve multiple contributions. Blended visual sea level cannot establish safe clearance.
* NOAA National Centers for Environmental Information (2023), [Coastal Relief Models](https://doi.org/10.25921/5ZN5-KN44). The provider reports a combined 2023 and 2025 edition label. The recorded [relief review](../../../december-source-review.md#regional-relief) covers these public NOAA data. NOAA provides no warranty. **Do not use for navigation.**
* The 2021 AWS inputs are Copernicus GLO-30 Public and GLO-90, including EGM2008 heights. The [public licences](https://dataspace.copernicus.eu/sites/default/files/media/files/2025-06/copernicus_contributing_mission_data_access_v2_cop_dem_licenses.pdf), read on December 22, 2026, grant distribution and adaptation with the adapted-product notices and liability sentences. The embedded [terrain credits](../../../../LICENSES/TERRAIN.md) carry both. The GLO-90 credit there omits the trademark sign, so the [release notices](../../../release-notices.md) supply the exact wording. The report contains no restricted Copernicus product or other elevation provider.
* No OSEA charts surround this region.
* The [NOAA ENC agreement](../../../../LICENSES/NOAA-ENC.txt) must be accepted before access. The manifest binds the reviewed agreement digest.

All embedded notice digests matched the repository files.

## Integrity and timing

The [report archive](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/51853602363/artifacts/17876167970) matched SHA-256 `6022d92c42b468759384a865fca51f070f9950ebf19cbbe71c75671a461449b6`. The generator checked local volumes before staging. The draft asset names, lengths and SHA-256 digests matched the report.

| Asset | Bytes | SHA-256 |
| --- | ---: | --- |
| Manifest | 9920 | `246aae225aff3817969d61b7f166c1922475ee75c1143572ed57e32a3057ce24` |
| noaa-west-3d.bbnpak.001 | 310706365 | `cd8982a52899069c1eba057efd4ca5df33650107c84b8042eec2b46032a50ee3` |

On hosted Linux amd64, acquisition took 84.56 seconds, input verification 47.15 seconds, composition 107.49 seconds and compression 3.05 seconds. Offline installation of 476222763 bytes took 4.30 seconds. Verification took 0.73 seconds and full offline decoding 2.90 seconds. Physical Raspberry Pi performance remains unmeasured.
