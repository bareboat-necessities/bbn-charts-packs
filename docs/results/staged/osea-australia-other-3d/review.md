# Surrounding waters and territories regional terrain

Reviewed on December 27, 2026 for the exact [manifest](osea-australia-other-3d.manifest.json) from [regional job 161241491982](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/52143094918/job/161241491982). See the [version 2 catalogue](https://github.com/bareboat-necessities/bbn-charts-packs/releases/download/catalog-v2/catalog.json) for availability.

## Coverage and installed data

The zoom 0 through 12 mask contains 993,670 tiles, including 740,973 at zoom 12. All thirteen counts and the tile index digest matched a separate calculation from the mask. The mask equals the `osea-australia-other` chart coverage. The job's reader decoded all tiles offline. The [installed database report](installed.json) matches the manifest for all 15 source, edition and datum combinations, including blends. The [completion record](verified.txt) identifies this pack.

The pinned exporter planned 637,790 distinct input requests from 64,547 windows. It completed that request set and verified 144,035 registered regional inputs. Not all providers have coverage in every window. The installed tiles use GEBCO, Copernicus GLO-90 and Copernicus GLO-30 only. The pack contains elevations and notices only. Its build prepares no charts. The manifest names the chart collections around the region, here NOAA and OSEA Australia, and these source records equal those of the [reviewed chart packs](../../chart-union-130.md).

The [routing data review](../../regional-terrain-staging.md#routing-data-review-december-27-2026) describes the checks. The [installed report](installed.json) is byte-identical to the previous report for this mask. The new manifest and input digest bind the current generator, regional catalogues and notices.

## Source review

* The [GEBCO 2026 grid](https://doi.org/10.5285/4f68d5c7-45eb-f999-e063-7086abc036fa) is resampled and blended under the [GEBCO grid terms](https://www.gebco.net/data-products/gridded-bathymetry/terms-of-use), read on December 22, 2026. The grid is in the public domain and may be adapted, with source acknowledgement and no suggestion of endorsement or official status. GEBCO states that it should not be used for navigation or safety at sea. Repeated GEBCO labels in the report preserve multiple contributions. Blended visual sea level cannot establish safe clearance.
* The 2021 AWS inputs are Copernicus GLO-30 Public and GLO-90, including EGM2008 heights. The [public licences](https://dataspace.copernicus.eu/sites/default/files/media/files/2025-06/copernicus_contributing_mission_data_access_v2_cop_dem_licenses.pdf), read on December 22, 2026, grant distribution and adaptation with the adapted-product notices and liability sentences. The embedded [terrain credits](../../../../LICENSES/TERRAIN.md) carry both. The GLO-90 credit there omits the trademark sign, so the [release notices](../../../release-notices.md) supply the exact wording. The report contains no restricted Copernicus product or other elevation provider.
* The [version 7 catalogue review](../../chart-union-130.md) identifies the surrounding OSEA charts. See the [survey review](../../depth-sources-76.md) and [OSEA credits](../../../../LICENSES/OSEA-NOTICES.md) for data licences, survey attribution and limitations. The [OSM terms](https://www.openstreetmap.org/copyright) require credit and ODbL for adapted databases.
* The [NOAA ENC agreement](../../../../LICENSES/NOAA-ENC.txt) must be accepted before access. The manifest binds the reviewed agreement digest.

All embedded notice digests matched the repository files.

## Integrity and timing

The [report archive](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/52143094918/artifacts/17991888905) matched SHA-256 `fb97ecbaece7e5d27aaf56e0fdac2e80919c73e0eb1a0ff403963e0546e7193e`. The generator checked local volumes before staging. The draft asset names, lengths and SHA-256 digests matched the report.

| Asset | Bytes | SHA-256 |
| --- | ---: | --- |
| Manifest | 8268 | `3e5115773b30ba70f48859188afb5c1d3bb273009892aa87a6be7a0e494a6635` |
| osea-australia-other-3d.bbnpak.001 | 1608270169 | `ab5d99f66b54cddcbc979ec2c59687be673378552540647e0a5f20525c3787ad` |

On hosted Linux amd64, acquisition took 912.10 seconds, input verification 138.72 seconds, composition 356.63 seconds and compression 20.07 seconds. Offline installation of 2362010916 bytes took 19.26 seconds. Verification took 3.04 seconds and full offline decoding 18.18 seconds. Physical Raspberry Pi performance remains unmeasured.
