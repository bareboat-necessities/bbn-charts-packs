# Britain south of 57.5 degrees north, Ireland, Channel and northern France regional terrain

Reviewed on December 27, 2026 for the exact [manifest](osea-europe-britain-3d.manifest.json) from [regional job 161304401891](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/52164145849/job/161304401891). See the [version 2 catalogue](https://github.com/bareboat-necessities/bbn-charts-packs/releases/download/catalog-v2/catalog.json) for availability.

## Coverage and installed data

The zoom 0 through 12 mask contains 182,076 tiles, including 135,473 at zoom 12. All thirteen counts and the tile index digest matched a separate calculation from the mask. The mask equals the `osea-europe-britain` chart coverage. The job's reader decoded all tiles offline. The [installed database report](installed.json) matches the manifest for all 13 source, edition and datum combinations, including blends. The [completion record](verified.txt) identifies this pack.

The pinned exporter planned 144,820 distinct input requests from 15,735 windows. It completed that request set and verified 36,632 registered regional inputs. Not all providers have coverage in every window. The installed tiles use GEBCO, Copernicus GLO-90 and Copernicus GLO-30 only. The pack contains elevations and notices only. Its build prepares no charts. The manifest names the chart collections around the region, here OSEA Europe, and these source records equal those of the [reviewed chart packs](../../chart-union-133.md).

The [routing data review](../../regional-terrain-staging.md#routing-data-review-december-27-2026) describes the checks. The border of this region moved, so the mask and the [installed report](installed.json) are new. The new manifest and input digest bind the current generator, regional catalogues and notices.

## Source review

* The [GEBCO 2026 grid](https://doi.org/10.5285/4f68d5c7-45eb-f999-e063-7086abc036fa) is resampled and blended under the [GEBCO grid terms](https://www.gebco.net/data-products/gridded-bathymetry/terms-of-use), read on December 22, 2026. The grid is in the public domain and may be adapted, with source acknowledgement and no suggestion of endorsement or official status. GEBCO states that it should not be used for navigation or safety at sea. Repeated GEBCO labels in the report preserve multiple contributions. Blended visual sea level cannot establish safe clearance.
* The 2021 AWS inputs are Copernicus GLO-30 Public and GLO-90, including EGM2008 heights. The [public licences](https://dataspace.copernicus.eu/sites/default/files/media/files/2025-06/copernicus_contributing_mission_data_access_v2_cop_dem_licenses.pdf), read on December 22, 2026, grant distribution and adaptation with the adapted-product notices and liability sentences. The embedded [terrain credits](../../../../LICENSES/TERRAIN.md) carry both. The GLO-90 credit there omits the trademark sign, so the [release notices](../../../release-notices.md) supply the exact wording. The report contains no restricted Copernicus product or other elevation provider.
* The [version 7 catalogue review](../../chart-union-133.md) identifies the surrounding OSEA charts. See the [survey review](../../depth-sources-76.md) and [OSEA credits](../../../../LICENSES/OSEA-NOTICES.md) for data licences, survey attribution and limitations. The [OSM terms](https://www.openstreetmap.org/copyright) require credit and ODbL for adapted databases.
* No NOAA charts surround this region. The pack uses no NOAA relief.

All embedded notice digests matched the repository files.

## Integrity and timing

The [report archive](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/52164145849/artifacts/17998037841) matched SHA-256 `024ae23df9089bbd136aac2366623fbc5d17a65fc8a0bd6d51fdc5543df128bc`. The generator checked local volumes before staging. The draft asset names, lengths and SHA-256 digests matched the report.

| Asset | Bytes | SHA-256 |
| --- | ---: | --- |
| Manifest | 7252 | `4e3483d91e30bf997e16dc1f454b99dcdebba785da96a9d067eaf107669c13a8` |
| osea-europe-britain-3d.bbnpak.001 | 272053225 | `d314c8ff67a5cc2c01acf4aabd9ac1bebededfc9239c6b89cb9a46e80703e559` |

On hosted Linux amd64, acquisition took 53.21 seconds, input verification 28.73 seconds, composition 57.40 seconds and compression 2.09 seconds. Offline installation of 388072882 bytes took 1.68 seconds. Verification took 0.54 seconds and full offline decoding 3.32 seconds. Physical Raspberry Pi performance remains unmeasured.
