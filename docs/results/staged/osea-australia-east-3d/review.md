# Eastern Australia and Tasmania regional terrain

Reviewed on December 24, 2026 for the exact [manifest](osea-australia-east-3d.manifest.json) from [regional job 159268383390](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/51534195389/job/159268383390). The [public catalogue](https://github.com/bareboat-necessities/bbn-charts-packs/releases/download/catalog-v1/catalog.json) determines availability.

## Coverage and installed data

The zoom 0 through 12 mask contains 106,087 tiles, including 78,507 at zoom 12. All thirteen counts and the tile index digest matched a separate calculation from the mask. The mask equals the `osea-australia-east` chart coverage. The job's reader decoded all tiles offline. The [installed database report](installed.json) matches the manifest for all 13 source, edition and datum combinations, including blends. The [completion record](verified.txt) identifies this pack.

The pinned exporter planned 87,240 distinct input requests from 8,493 windows. It completed that request set and verified 46,030 registered regional inputs. Not all providers have coverage in every window. The installed tiles use GEBCO, Copernicus GLO-90 and Copernicus GLO-30 only. All 3,582 prepared chart identities and revision fingerprints, 3,582 OSEA Australia, matched the installed inventories in the [chart validation reports](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/51533301438). All source records equal those of the [reviewed chart packs](../../chart-union-1038.md).

## Source review

* The [GEBCO 2026 grid](https://doi.org/10.5285/4f68d5c7-45eb-f999-e063-7086abc036fa) is resampled and blended under the [GEBCO grid terms](https://www.gebco.net/data-products/gridded-bathymetry/terms-of-use), read on December 22, 2026. The grid is in the public domain and may be adapted, with source acknowledgement and no suggestion of endorsement or official status. GEBCO states that it should not be used for navigation or safety at sea. Repeated GEBCO labels in the report preserve multiple contributions. Blended visual sea level cannot establish safe clearance.
* The 2021 AWS inputs are Copernicus GLO-30 Public and GLO-90, including EGM2008 heights. The [public licences](https://dataspace.copernicus.eu/sites/default/files/media/files/2025-06/copernicus_contributing_mission_data_access_v2_cop_dem_licenses.pdf), read on December 22, 2026, grant distribution and adaptation with the adapted-product notices and liability sentences. The embedded [terrain credits](../../../../LICENSES/TERRAIN.md) carry both. The GLO-90 credit there omits the trademark sign, so the [release notices](../../../release-notices.md) supply the exact wording. The report contains no restricted Copernicus product or other elevation provider.
* The overlapping OSEA charts use the reviewed Australian catalogue with SHA-256 `ff365ff22e72204b8b360dd40c0c1f78005e76dd9136a85a54f759c5e187549a`. The [depth source review](../../depth-sources-76.md) covers their depth inputs and binds this exact catalogue. The [shoreline review](../../shoreline-967.md) and [OSM and OSEA credits](../../../../LICENSES/OSEA-NOTICES.md) apply. The [OSM terms](https://www.openstreetmap.org/copyright) require credit and ODbL for adapted databases.
* The pack uses no NOAA chart or relief input.

All embedded notice digests matched the repository files.

## Integrity and timing

The [report archive](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/51534195389/artifacts/17769137041) matched SHA-256 `1b4275f5d95451c22481677b8481914bd5354d87a02a606e1d39bdfacbc85547`. The generator checked the local volumes before staging. All uploaded assets matched the GitHub draft inventory by name, size and SHA-256.

| Asset | Bytes | SHA-256 |
| --- | ---: | --- |
| Manifest | 7,168 | `85592da4ee7b5a8ced1b5e396a2d345ae4de261111d62aec478af8cb5473c943` |
| Volume 001 | 147,289,127 | `4bcc569072c202bbb9f5ae9c68913692f64eeaad071c3597305d2cc958a464d3` |

On hosted Linux amd64, acquisition took 2,269.35 seconds, input verification 56.08 seconds, composition 370.36 seconds and compression 1.14 seconds. Offline installation of 210,994,131 bytes took 0.51 seconds. Verification took 0.33 seconds and full offline decoding 1.97 seconds. Physical Raspberry Pi performance remains unmeasured.
