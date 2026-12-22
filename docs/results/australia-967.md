# Australian vector trials with build 967

On 22 December 2026 the [native generator and reader](reader-967.md) installed all 3,582 chart IDs in the [current Australian catalogue](pacific-inputs-967.md). The three regions contain 3,659 references. All 77 shared references agree on their revisions. The first three bands have 24, 216 and 212 IDs respectively. Bands 4 and 5 share 1,565 physical frames, giving 2,017 physical frames across all bands.

The combined volumes measured **958,823,173 bytes** and the installations occupied **1,306,141,569 bytes**. The [measurements and hashes](australia-967.json) include the generation inputs, manifests, installed inventories, verified volumes and renderings. All trials used local Linux amd64, software Vulkan, four feature shards and four depth shades.

| Pack | Chart IDs | Download bytes | Installed bytes | Cold preparation s | Offline install s | Peak installer KiB | Verify s |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| osea-australia-east | 1,490 | 504,266,856 | 685,988,946 | 28.58 | 4.22 | 69,404 | 1.89 |
| osea-australia-west | 1,908 | 374,258,374 | 509,750,041 | 22.62 | 4.52 | 69,448 | 1.66 |
| osea-australia-other | 261 | 80,297,943 | 110,402,582 | 8.87 | 0.73 | 69,540 | 0.34 |

Warm checks reported zero chart decodes, mesh preparations and feature commits. All 20 pairs of local and installed images matched byte for byte across Sydney, Melbourne, Fremantle and the Cocos Islands in day, dusk, night, rotated and tilted views.

## Input and redistribution checks

The catalogue SHA-256 is `c1b3c97a06002deb8a5e81f62e25e2938ee0ae0a21b3b0747c86e9b846f83dd8`. A second local check verified the sizes and SHA-256 digests of all 76 geography archives and 414 depth files and compared every chart ID's geography and depth assignment against the catalogue. Of the 414 files, 346 use the Australian national grid alone, 53 use Perth alone, three combine both and 12 use GEBCO. Each source lists modeled data with mean sea level as its datum.

Keep the [source credits and processing notices](../../LICENSES/OSEA-NOTICES.md) with the adapted ODbL database. The [national](https://ecat.ga.gov.au/geonetwork/srv/api/records/7ff1f558-8ef4-427b-9696-007b76aab2c6) and [Perth](https://ecat.ga.gov.au/geonetwork/srv/api/records/61a348f7-077f-476a-b8a2-b8e3feb2a304) records identify CC BY 4.0. The reviewed material is derived contours and areas. Preserve the Geoscience Australia, Australian Hydrographic Office and CSIRO acknowledgements and the [GEBCO conditions](https://www.gebco.net/data-products/gridded-bathymetry/terms-of-use). No individual survey files or external portrayal artwork are authorized by this review.

**For evaluation only. Not for navigation.** This review covers these three vector inputs only. Each regional terrain build requires its own source and coverage checks.
