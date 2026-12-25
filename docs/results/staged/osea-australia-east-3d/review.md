# Eastern Australia and Tasmania regional terrain

Reviewed on December 25, 2026 for the exact [manifest](osea-australia-east-3d.manifest.json) from [regional job 160315142025](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/51853602363/job/160315142025). See the [version 2 catalogue](https://github.com/bareboat-necessities/bbn-charts-packs/releases/download/catalog-v2/catalog.json) for availability.

## Coverage and installed data

The zoom 0 through 12 mask contains 106,087 tiles, including 78,507 at zoom 12. All thirteen counts and the tile index digest matched a separate calculation from the mask. The mask equals the `osea-australia-east` chart coverage. The job's reader decoded all tiles offline. The [installed database report](installed.json) matches the manifest for all 13 source, edition and datum combinations, including blends. The [completion record](verified.txt) identifies this pack.

The pinned exporter planned 87,240 distinct input requests from 8,493 windows. It completed that request set and verified 38677 registered regional inputs. Not all providers have coverage in every window. The installed tiles use GEBCO, Copernicus GLO-90 and Copernicus GLO-30 only. The pack contains elevations and notices only. Its build prepares no charts. The manifest names the chart collections around the region, here OSEA Australia, and these source records equal those of the [reviewed chart packs](../../chart-union-1131.md).

The [version 2 review](../../regional-terrain-staging.md) describes the independent replay. The [installed report](installed.json) is byte-identical to the previous report for this mask. The new manifest and input digest bind the current generator, regional catalogues and notices.

## Source review

* The [GEBCO 2026 grid](https://doi.org/10.5285/4f68d5c7-45eb-f999-e063-7086abc036fa) is resampled and blended under the [GEBCO grid terms](https://www.gebco.net/data-products/gridded-bathymetry/terms-of-use), read on December 22, 2026. The grid is in the public domain and may be adapted, with source acknowledgement and no suggestion of endorsement or official status. GEBCO states that it should not be used for navigation or safety at sea. Repeated GEBCO labels in the report preserve multiple contributions. Blended visual sea level cannot establish safe clearance.
* The 2021 AWS inputs are Copernicus GLO-30 Public and GLO-90, including EGM2008 heights. The [public licences](https://dataspace.copernicus.eu/sites/default/files/media/files/2025-06/copernicus_contributing_mission_data_access_v2_cop_dem_licenses.pdf), read on December 22, 2026, grant distribution and adaptation with the adapted-product notices and liability sentences. The embedded [terrain credits](../../../../LICENSES/TERRAIN.md) carry both. The GLO-90 credit there omits the trademark sign, so the [release notices](../../../release-notices.md) supply the exact wording. The report contains no restricted Copernicus product or other elevation provider.
* The [version 7 catalogue review](../../chart-union-1131.md) identifies the surrounding OSEA charts. See the [survey review](../../depth-sources-76.md) and [OSEA credits](../../../../LICENSES/OSEA-NOTICES.md) for data licences, survey attribution and limitations. The [OSM terms](https://www.openstreetmap.org/copyright) require credit and ODbL for adapted databases.
* No NOAA charts surround this region. The pack uses no NOAA relief.

All embedded notice digests matched the repository files.

## Integrity and timing

The [report archive](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/51853602363/artifacts/17876513055) matched SHA-256 `bc5bdfc1535fe53874898e1058b2ab36f7ff963654720dd00dd04a0cb35245c3`. The generator checked local volumes before staging. The draft asset names, lengths and SHA-256 digests matched the report.

| Asset | Bytes | SHA-256 |
| --- | ---: | --- |
| Manifest | 7071 | `dacbbde7e7758877a83273d44ccd80bb7bfc792a12fceffafaaf2bd115a03a90` |
| osea-australia-east-3d.bbnpak.001 | 147260204 | `36bd1bacd50b04be52cb93916a3b6db54e0f3bf13ff3db7a01995fb3ce695852` |

On hosted Linux amd64, acquisition took 42.89 seconds, input verification 24.38 seconds, composition 58.96 seconds and compression 1.10 seconds. Offline installation of 210715603 bytes took 0.68 seconds. Verification took 0.33 seconds and full offline decoding 1.97 seconds. Physical Raspberry Pi performance remains unmeasured.
