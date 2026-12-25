# Skagerrak, Oslofjord, Denmark, Sweden and western Baltic regional terrain

Reviewed on December 25, 2026 for the exact [manifest](osea-europe-straits-3d.manifest.json) from [regional job 160315142064](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/51853602363/job/160315142064). See the [version 2 catalogue](https://github.com/bareboat-necessities/bbn-charts-packs/releases/download/catalog-v2/catalog.json) for availability.

## Coverage and installed data

The zoom 0 through 12 mask contains 53,729 tiles, including 39,305 at zoom 12. All thirteen counts and the tile index digest matched a separate calculation from the mask. The mask equals the `osea-europe-straits` chart coverage. The job's reader decoded all tiles offline. The [installed database report](installed.json) matches the manifest for all 13 source, edition and datum combinations, including blends. The [completion record](verified.txt) identifies this pack.

The pinned exporter planned 69,060 distinct input requests from 7,886 windows. It completed that request set and verified 40354 registered regional inputs. Not all providers have coverage in every window. The installed tiles use GEBCO, Copernicus GLO-90 and Copernicus GLO-30 only. The pack contains elevations and notices only. Its build prepares no charts. The manifest names the chart collections around the region, here OSEA Europe, and these source records equal those of the [reviewed chart packs](../../chart-union-1131.md).

The [version 2 review](../../regional-terrain-staging.md) describes the independent replay. The [installed report](installed.json) is byte-identical to the previous report for this mask. The new manifest and input digest bind the current generator, regional catalogues and notices.

## Source review

* The [GEBCO 2026 grid](https://doi.org/10.5285/4f68d5c7-45eb-f999-e063-7086abc036fa) is resampled and blended under the [GEBCO grid terms](https://www.gebco.net/data-products/gridded-bathymetry/terms-of-use), read on December 22, 2026. The grid is in the public domain and may be adapted, with source acknowledgement and no suggestion of endorsement or official status. GEBCO states that it should not be used for navigation or safety at sea. Repeated GEBCO labels in the report preserve multiple contributions. Blended visual sea level cannot establish safe clearance.
* The 2021 AWS inputs are Copernicus GLO-30 Public and GLO-90, including EGM2008 heights. The [public licences](https://dataspace.copernicus.eu/sites/default/files/media/files/2025-06/copernicus_contributing_mission_data_access_v2_cop_dem_licenses.pdf), read on December 22, 2026, grant distribution and adaptation with the adapted-product notices and liability sentences. The embedded [terrain credits](../../../../LICENSES/TERRAIN.md) carry both. The GLO-90 credit there omits the trademark sign, so the [release notices](../../../release-notices.md) supply the exact wording. The report contains no restricted Copernicus product or other elevation provider.
* The [version 7 catalogue review](../../chart-union-1131.md) identifies the surrounding OSEA charts. See the [survey review](../../depth-sources-76.md) and [OSEA credits](../../../../LICENSES/OSEA-NOTICES.md) for data licences, survey attribution and limitations. The [OSM terms](https://www.openstreetmap.org/copyright) require credit and ODbL for adapted databases.
* No NOAA charts surround this region. The pack uses no NOAA relief.

All embedded notice digests matched the repository files.

## Integrity and timing

The [report archive](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/51853602363/artifacts/17876167970) matched SHA-256 `6022d92c42b468759384a865fca51f070f9950ebf19cbbe71c75671a461449b6`. The generator checked local volumes before staging. The draft asset names, lengths and SHA-256 digests matched the report.

| Asset | Bytes | SHA-256 |
| --- | ---: | --- |
| Manifest | 7148 | `c10de8a9fb215ae184d5a6168de40f91ac32dbefa9da0fd88b5cea4a27731486` |
| osea-europe-straits-3d.bbnpak.001 | 80402952 | `2acb0899818cc42e9e6ccc00301600e99d29e88e8d53e757115b61a719b91c2f` |

On hosted Linux amd64, acquisition took 62.07 seconds, input verification 44.19 seconds, composition 52.74 seconds and compression 0.85 seconds. Offline installation of 112440033 bytes took 1.05 seconds. Verification took 0.23 seconds and full offline decoding 0.93 seconds. Physical Raspberry Pi performance remains unmeasured.
