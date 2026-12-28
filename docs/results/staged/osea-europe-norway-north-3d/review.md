# Northern Norway, Iceland, East Greenland and the Barents Sea regional terrain

Reviewed on 28 December 2026 using [the regional validation run](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/52250310951). The [European catalogue review](../../europe-101.md) and [pack review](../../europe-101-packs.md) record the shared chart inputs.

## Coverage and installed data

The relief mask matches `osea-europe-norway-north`. There are 704,710 tile references across zooms 0 through 12, including 525,837 at zoom 12. The [installed index and source report](installed.json) agrees with the manifest. Its bytes match the previous installed report. The regional source inventories and notice digests are unchanged. The [verification record](verified.txt) identifies this pack.

## Source review

* The [GEBCO 2026 grid](https://doi.org/10.5285/4f68d5c7-45eb-f999-e063-7086abc036fa) is resampled and blended under the [GEBCO grid terms](https://www.gebco.net/data-products/gridded-bathymetry/terms-of-use), read on December 22, 2026. The grid is in the public domain and may be adapted, with source acknowledgement and no suggestion of endorsement or official status. GEBCO states that it should not be used for navigation or safety at sea. Repeated GEBCO labels in the report preserve multiple contributions. Blended visual sea level cannot establish safe clearance.
* The 2021 AWS inputs are Copernicus GLO-30 Public and GLO-90, including EGM2008 heights. The [public licences](https://dataspace.copernicus.eu/sites/default/files/media/files/2025-06/copernicus_contributing_mission_data_access_v2_cop_dem_licenses.pdf), read on December 22, 2026, grant distribution and adaptation with the adapted-product notices and liability sentences. The embedded [terrain credits](../../../../LICENSES/TERRAIN.md) carry both. The GLO-90 credit there omits the trademark sign, so the [release notices](../../../release-notices.md) supply the exact wording. The report contains no restricted Copernicus product or other elevation provider.
* The [version 7 catalogue review](../../europe-101-packs.md) identifies the surrounding OSEA charts. See the [survey review](../../depth-sources-76.md) and [OSEA credits](../../../../LICENSES/OSEA-NOTICES.md) for data licences, survey attribution and limitations. The [OSM terms](https://www.openstreetmap.org/copyright) require credit and ODbL for adapted databases.
* No NOAA charts surround this region. The pack uses no NOAA relief.

All embedded notice digests matched the repository files.

## Integrity

The [report archive](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/52250310951/artifacts/18032838130) matched its GitHub SHA-256 digest `9657e297d9a322c2755931622c06dff5f6e1b918db3162e9744c60eb0df712eb`.

| Asset | Bytes | SHA-256 |
| --- | ---: | --- |
| [Manifest](osea-europe-norway-north-3d.manifest.json) | 7,276 | `5a0463578efc3ffac989200a1958a744db1f3b9a66ff91406ec77b7778d70899` |
| osea-europe-norway-north-3d.bbnpak.001 | 743,576,872 | `3552818e144f15bb5f3f02a1225e85f2f4f9eba533ae6d7a1538c0cf63a17f62` |
