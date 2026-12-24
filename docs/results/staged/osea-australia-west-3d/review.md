# Western, southern and northern Australia regional terrain

Reviewed on December 24, 2026 for the exact [manifest](osea-australia-west-3d.manifest.json) from [regional job 159268383418](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/51534195389/job/159268383418). The [public catalogue](https://github.com/bareboat-necessities/bbn-charts-packs/releases/download/catalog-v1/catalog.json) determines availability.

## Coverage and installed data

The zoom 0 through 12 mask contains 147,048 tiles, including 108,982 at zoom 12. All thirteen counts and the tile index digest matched a separate calculation from the mask. The mask equals the `osea-australia-west` chart coverage. The job's reader decoded all tiles offline. The [installed database report](installed.json) matches the manifest for all 13 source, edition and datum combinations, including blends. The [completion record](verified.txt) identifies this pack.

The pinned exporter planned 118,054 distinct input requests from 11,661 windows. It completed that request set and verified 63,830 registered regional inputs. Not all providers have coverage in every window. The installed tiles use GEBCO, Copernicus GLO-90 and Copernicus GLO-30 only. All 3,582 prepared chart identities and revision fingerprints, 3,582 OSEA Australia, matched the installed inventories in the [chart validation reports](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/51533301438). All source records equal those of the [reviewed chart packs](../../chart-union-1038.md).

## Source review

* The [GEBCO 2026 grid](https://doi.org/10.5285/4f68d5c7-45eb-f999-e063-7086abc036fa) is resampled and blended under the [GEBCO grid terms](https://www.gebco.net/data-products/gridded-bathymetry/terms-of-use), read on December 22, 2026. The grid is in the public domain and may be adapted, with source acknowledgement and no suggestion of endorsement or official status. GEBCO states that it should not be used for navigation or safety at sea. Repeated GEBCO labels in the report preserve multiple contributions. Blended visual sea level cannot establish safe clearance.
* The 2021 AWS inputs are Copernicus GLO-30 Public and GLO-90, including EGM2008 heights. The [public licences](https://dataspace.copernicus.eu/sites/default/files/media/files/2025-06/copernicus_contributing_mission_data_access_v2_cop_dem_licenses.pdf), read on December 22, 2026, grant distribution and adaptation with the adapted-product notices and liability sentences. The embedded [terrain credits](../../../../LICENSES/TERRAIN.md) carry both. The GLO-90 credit there omits the trademark sign, so the [release notices](../../../release-notices.md) supply the exact wording. The report contains no restricted Copernicus product or other elevation provider.
* The overlapping OSEA charts use the reviewed Australian catalogue with SHA-256 `ff365ff22e72204b8b360dd40c0c1f78005e76dd9136a85a54f759c5e187549a`. The [depth source review](../../depth-sources-76.md) covers their depth inputs and binds this exact catalogue. The [shoreline review](../../shoreline-967.md) and [OSM and OSEA credits](../../../../LICENSES/OSEA-NOTICES.md) apply. The [OSM terms](https://www.openstreetmap.org/copyright) require credit and ODbL for adapted databases.
* The pack uses no NOAA chart or relief input.

All embedded notice digests matched the repository files.

## Integrity and timing

The [report archive](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/51534195389/artifacts/17776245878) matched SHA-256 `65637a5a8917873aacdeee53be31ef252ded4770950871a2f178eaa398b1d454`. The generator checked the local volumes before staging. All uploaded assets matched the GitHub draft inventory by name, size and SHA-256.

| Asset | Bytes | SHA-256 |
| --- | ---: | --- |
| Manifest | 7,193 | `4814dbbbfd5a747f61aeb45cc7c07293c1d8844fd2730bc8b624b3e9cd4579b4` |
| Volume 001 | 196,761,287 | `6dc78130f11ca7419520877d52fc94bc87bfe7fbe44c7d9cba3da7bfaa5c22dd` |

On hosted Linux amd64, acquisition took 3,963.05 seconds, input verification 146.21 seconds, composition 807.89 seconds and compression 2.43 seconds. Offline installation of 274,619,691 bytes took 0.90 seconds. Verification took 0.54 seconds and full offline decoding 3.15 seconds. Physical Raspberry Pi performance remains unmeasured.
