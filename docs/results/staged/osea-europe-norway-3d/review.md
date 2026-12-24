# Norway south of 65 degrees north regional terrain

Reviewed on December 24, 2026 for the exact [manifest](osea-europe-norway-3d.manifest.json) from [regional job 159102610745](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/51483523398/job/159102610745). The [public catalogue](https://github.com/bareboat-necessities/bbn-charts-packs/releases/download/catalog-v1/catalog.json) determines availability.

## Coverage and installed data

The zoom 0 through 12 mask contains 32,576 tiles, including 23,742 at zoom 12. All thirteen counts and the tile index digest matched a separate calculation from the mask. The mask equals the `osea-europe-norway` chart coverage. The job's reader decoded all tiles offline. The [installed database report](installed.json) matches the manifest for all 13 source, edition and datum combinations, including blends. The [completion record](verified.txt) identifies this pack.

The pinned exporter planned 44,334 distinct input requests from 4,997 windows. It completed that request set and verified 19,238 registered regional inputs. Not all providers have coverage in every window. GEBCO source type identifiers were unavailable from the provider for 22 of the 22 logged GEBCO inputs. The generator treats these identifiers as optional metadata. They do not enter the elevations. The installed tiles use GEBCO, Copernicus GLO-90 and Copernicus GLO-30 only. All 8,624 prepared chart identities and revision fingerprints, 8,624 OSEA Europe, matched the installed inventories in the [chart validation reports](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/51474400711). All source records equal those of the [reviewed chart packs](../../chart-union-1038.md).

## Source review

* The [GEBCO 2026 grid](https://doi.org/10.5285/4f68d5c7-45eb-f999-e063-7086abc036fa) is resampled and blended under the [GEBCO grid terms](https://www.gebco.net/data-products/gridded-bathymetry/terms-of-use), read on December 22, 2026. The grid is in the public domain and may be adapted, with source acknowledgement and no suggestion of endorsement or official status. GEBCO states that it should not be used for navigation or safety at sea. Repeated GEBCO labels in the report preserve multiple contributions. Blended visual sea level cannot establish safe clearance.
* The 2021 AWS inputs are Copernicus GLO-30 Public and GLO-90, including EGM2008 heights. The [public licences](https://dataspace.copernicus.eu/sites/default/files/media/files/2025-06/copernicus_contributing_mission_data_access_v2_cop_dem_licenses.pdf), read on December 22, 2026, grant distribution and adaptation with the adapted-product notices and liability sentences. The embedded [terrain credits](../../../../LICENSES/TERRAIN.md) carry both. The GLO-90 credit there omits the trademark sign, so the [release notices](../../../release-notices.md) supply the exact wording. The report contains no restricted Copernicus product or other elevation provider.
* The overlapping OSEA charts use the reviewed European catalogue with SHA-256 `226c3ddf3f0a015b3aee6d0ce0f6c5bc5640827874a57e3ae090e69e8fc04bba`. The [depth source review](../../depth-sources-76.md) covers their depth inputs and binds this exact catalogue. The [shoreline review](../../shoreline-967.md) and [OSM and OSEA credits](../../../../LICENSES/OSEA-NOTICES.md) apply. The [OSM terms](https://www.openstreetmap.org/copyright) require credit and ODbL for adapted databases.
* The pack uses no NOAA chart or relief input.

All embedded notice digests matched the repository files.

## Integrity and timing

The [report archive](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/51483523398/artifacts/17744673391) matched SHA-256 `34597f4bab86cb8b2aea0c83d69fdceed4f3dcf5e2bb02d600c7e869d2f512e4`. The generator checked the local volumes before staging. All uploaded assets matched the GitHub draft inventory by name, size and SHA-256.

| Asset | Bytes | SHA-256 |
| --- | ---: | --- |
| Manifest | 7,160 | `6e6a348e24c34c92de238626b144b169004694e1e077a3bee1af68544e4a5ddd` |
| Volume 001 | 47,404,550 | `acf93c5e36bb656e25785b2fc3ff622ab6959b3aada4bb582141e59c47dbc2c3` |

On hosted Linux amd64, acquisition took 372.79 seconds, input verification 33.34 seconds, composition 136.93 seconds and compression 0.58 seconds. Offline installation of 71,068,990 bytes took 0.29 seconds. Verification took 0.19 seconds and full offline decoding 0.71 seconds. Physical Raspberry Pi performance remains unmeasured.
