# Skagerrak, Oslofjord, Denmark, Sweden and western Baltic regional terrain

Reviewed on December 24, 2026 for the exact [manifest](osea-europe-straits-3d.manifest.json) from [regional job 159268383349](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/51534195389/job/159268383349). The [public catalogue](https://github.com/bareboat-necessities/bbn-charts-packs/releases/download/catalog-v1/catalog.json) determines availability.

## Coverage and installed data

The zoom 0 through 12 mask contains 88,412 tiles, including 64,712 at zoom 12. All thirteen counts and the tile index digest matched a separate calculation from the mask. The mask equals the `osea-europe-straits` chart coverage. The job's reader decoded all tiles offline. The [installed database report](installed.json) matches the manifest for all 13 source, edition and datum combinations, including blends. The [completion record](verified.txt) identifies this pack.

The pinned exporter planned 110,629 distinct input requests from 12,804 windows. It completed that request set and verified 64,091 registered regional inputs. Not all providers have coverage in every window. The installed tiles use GEBCO, Copernicus GLO-90 and Copernicus GLO-30 only. All 13,991 prepared chart identities and revision fingerprints, 13,991 OSEA Europe, matched the installed inventories in the [chart validation reports](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/51533301438). All source records equal those of the [reviewed chart packs](../../chart-union-1038.md).

## Source review

* The [GEBCO 2026 grid](https://doi.org/10.5285/4f68d5c7-45eb-f999-e063-7086abc036fa) is resampled and blended under the [GEBCO grid terms](https://www.gebco.net/data-products/gridded-bathymetry/terms-of-use), read on December 22, 2026. The grid is in the public domain and may be adapted, with source acknowledgement and no suggestion of endorsement or official status. GEBCO states that it should not be used for navigation or safety at sea. Repeated GEBCO labels in the report preserve multiple contributions. Blended visual sea level cannot establish safe clearance.
* The 2021 AWS inputs are Copernicus GLO-30 Public and GLO-90, including EGM2008 heights. The [public licences](https://dataspace.copernicus.eu/sites/default/files/media/files/2025-06/copernicus_contributing_mission_data_access_v2_cop_dem_licenses.pdf), read on December 22, 2026, grant distribution and adaptation with the adapted-product notices and liability sentences. The embedded [terrain credits](../../../../LICENSES/TERRAIN.md) carry both. The GLO-90 credit there omits the trademark sign, so the [release notices](../../../release-notices.md) supply the exact wording. The report contains no restricted Copernicus product or other elevation provider.
* The overlapping OSEA charts use the reviewed European catalogue with SHA-256 `226c3ddf3f0a015b3aee6d0ce0f6c5bc5640827874a57e3ae090e69e8fc04bba`. The [depth source review](../../depth-sources-76.md) covers their depth inputs and binds this exact catalogue. The [shoreline review](../../shoreline-967.md) and [OSM and OSEA credits](../../../../LICENSES/OSEA-NOTICES.md) apply. The [OSM terms](https://www.openstreetmap.org/copyright) require credit and ODbL for adapted databases.
* The pack uses no NOAA chart or relief input.

All embedded notice digests matched the repository files.

## Integrity and timing

The [report archive](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/51534195389/artifacts/17770173278) matched SHA-256 `83ad9ad9289c25020df431ec5cdd8c5cb5e140b04001011f8fcb307bc6fb7fac`. The generator checked the local volumes before staging. All uploaded assets matched the GitHub draft inventory by name, size and SHA-256.

| Asset | Bytes | SHA-256 |
| --- | ---: | --- |
| Manifest | 7,265 | `c580c8bc9bec1126ef9f4bd1d6d452833eb7f92159df4cb111a61acea7f6fe8c` |
| Volume 001 | 112,052,168 | `cc8f4fde4134195613a687e7c087af8e57770d766a5f1ffff08a368989681a02` |

On hosted Linux amd64, acquisition took 1,131.89 seconds, input verification 85.19 seconds, composition 299.38 seconds and compression 0.83 seconds. Offline installation of 158,337,227 bytes took 0.40 seconds. Verification took 0.26 seconds and full offline decoding 1.62 seconds. Physical Raspberry Pi performance remains unmeasured.
