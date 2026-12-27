# Norway south of 65 degrees north, northern Scotland and the Faroes regional terrain

Reviewed on December 27, 2026 for the exact [manifest](osea-europe-norway-3d.manifest.json) from [regional job 161304401784](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/52164145849/job/161304401784). See the [version 2 catalogue](https://github.com/bareboat-necessities/bbn-charts-packs/releases/download/catalog-v2/catalog.json) for availability.

## Coverage and installed data

The zoom 0 through 12 mask contains 55,794 tiles, including 41,023 at zoom 12. All thirteen counts and the tile index digest matched a separate calculation from the mask. The mask equals the `osea-europe-norway` chart coverage. The job's reader decoded all tiles offline. The [installed database report](installed.json) matches the manifest for all 13 source, edition and datum combinations, including blends. The [completion record](verified.txt) identifies this pack.

The pinned exporter planned 60,006 distinct input requests from 6,649 windows. It completed that request set and verified 21,147 registered regional inputs. Not all providers have coverage in every window. GEBCO source type identifiers were unavailable from the provider for 34 of the 34 logged GEBCO inputs. The generator treats these identifiers as optional metadata. They do not enter the elevations. The installed tiles use GEBCO, Copernicus GLO-90 and Copernicus GLO-30 only. The pack contains elevations and notices only. Its build prepares no charts. The manifest names the chart collections around the region, here OSEA Europe, and these source records equal those of the [reviewed chart packs](../../chart-union-133.md).

The [routing data review](../../regional-terrain-staging.md#routing-data-review-december-27-2026) describes the checks. The border of this region moved, so the mask and the [installed report](installed.json) are new. The new manifest and input digest bind the current generator, regional catalogues and notices.

## Source review

* The [GEBCO 2026 grid](https://doi.org/10.5285/4f68d5c7-45eb-f999-e063-7086abc036fa) is resampled and blended under the [GEBCO grid terms](https://www.gebco.net/data-products/gridded-bathymetry/terms-of-use), read on December 22, 2026. The grid is in the public domain and may be adapted, with source acknowledgement and no suggestion of endorsement or official status. GEBCO states that it should not be used for navigation or safety at sea. Repeated GEBCO labels in the report preserve multiple contributions. Blended visual sea level cannot establish safe clearance.
* The 2021 AWS inputs are Copernicus GLO-30 Public and GLO-90, including EGM2008 heights. The [public licences](https://dataspace.copernicus.eu/sites/default/files/media/files/2025-06/copernicus_contributing_mission_data_access_v2_cop_dem_licenses.pdf), read on December 22, 2026, grant distribution and adaptation with the adapted-product notices and liability sentences. The embedded [terrain credits](../../../../LICENSES/TERRAIN.md) carry both. The GLO-90 credit there omits the trademark sign, so the [release notices](../../../release-notices.md) supply the exact wording. The report contains no restricted Copernicus product or other elevation provider.
* The [version 7 catalogue review](../../chart-union-133.md) identifies the surrounding OSEA charts. See the [survey review](../../depth-sources-76.md) and [OSEA credits](../../../../LICENSES/OSEA-NOTICES.md) for data licences, survey attribution and limitations. The [OSM terms](https://www.openstreetmap.org/copyright) require credit and ODbL for adapted databases.
* No NOAA charts surround this region. The pack uses no NOAA relief.

All embedded notice digests matched the repository files.

## Integrity and timing

The [report archive](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/52164145849/artifacts/17998485090) matched SHA-256 `c1107e8c463a6ff38404a325ab389bad6164541b1e67000645f5f37c161c4a87`. The generator checked local volumes before staging. The draft asset names, lengths and SHA-256 digests matched the report.

| Asset | Bytes | SHA-256 |
| --- | ---: | --- |
| Manifest | 7127 | `f28158fda7fa16aa01fc58b708598652de2ac7163b0de21d4855cf0b990560a3` |
| osea-europe-norway-3d.bbnpak.001 | 76384678 | `34ca4079f8a8221f64becee05f7103724944113298541c0ef9a0a16cb9cba9ae` |

On hosted Linux amd64, acquisition took 104.65 seconds, input verification 10.94 seconds, composition 25.69 seconds and compression 0.84 seconds. Offline installation of 111213824 bytes took 1.02 seconds. Verification took 0.19 seconds and full offline decoding 0.74 seconds. Physical Raspberry Pi performance remains unmeasured.
