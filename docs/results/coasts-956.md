# Verify the NOAA Pacific and Southeast Europe trials with build 956

On December 22, 2026 the [native pack writer](https://github.com/bareboat-necessities/bbn-charts-packs/tree/7113b6d5d6e9ef1a5a72fc9b25320afce4a70ded) ran on local Linux amd64 with [Chartplotter build 956](pacific-956.md). These are local round trips on RAM-backed storage. No physical Raspberry Pi measurements or public release assets are represented here.

| Pack | Chart IDs | Features | Compressed bytes | Installed bytes | Download s | Cold s | Warm s | Compression s | Install s | Verify s | Install peak KiB |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| noaa-pacific | 444 | 204,540 | 357,990,273 | 532,837,872 | 61.64 | 22.52 | 0.34 | 4.29 | 3.65 | 1.73 | 120,688 |
| osea-europe-southeast | 2,497 | 792,897 | 1,182,970,119 | 1,588,808,421 | 16.34 | 35.93 | 1.19 | 11.24 | 8.03 | 3.65 | 176,596 |

Download time covers acquisition and source checks. Cold and warm times include the full preparation command. Wait4 peak RSS can include the generator's pre-exec memory. It does not isolate installer allocations.

## NOAA collection review

The consolidated [NOAA exchange set](https://charts.noaa.gov/ENCs/ENCs.shtml) covered all 7,114 eligible cells across six usage bands. The active catalogue and footprint XML matched both before and after acquisition. Their SHA-256 digests were `b415f3a9b067e3df6b4790b105829b4b28aefaaeb731932401c8e0d98dd0fb22` and `9169c111a16bd0219dc2414a193280cec0bc4f10f6f01d459822ce9d9e3913b8` respectively. The national exchange agreement matched `27b503af0727216809c8cc9cd73a8895073f43535f4e1bdba8b0b14c599f848f`. The reader displayed the [reviewed text](../../LICENSES/NOAA-ENC.txt) when installing. Without acceptance, the offline CLI exited with status 3 and requested explicit agreement before reading the volume. The publisher trial installed with explicit assent. This review is at the collection level.

Keep the [complete NOAA agreement](https://charts.noaa.gov/ENCs/Agreement.shtml), official source link, BBN modifications and unofficial chart warning visible. The [public container conditions](../december-source-review.md#noaa-enc) apply. Each recipient must independently accept before chart access. The publisher's assent cannot cover anyone else.

## OSEA Europe review

The [v6 catalogue](https://github.com/bareboat-necessities/osm-chart-tiles/releases/tag/tiles-europe-catalog-v6) matched the reviewed SHA-256 `0c4ffdc7812034704408fb9fed7937c6720344aec3e0afa5d204c937b8b73e38`. Its hydrographic inventory lists only the interpolated historical HE622 grids [972152](https://doi.pangaea.de/10.1594/PANGAEA.972152) and [972153](https://doi.pangaea.de/10.1594/PANGAEA.972153). Both records specify CC BY 4.0. Keep the [authors, original DOIs, MSL, survey dates and processing notices](../../LICENSES/OSEA-NOTICES.md), preserve visible OSM credit and keep the adapted geographic database available under ODbL 1.0. These data are unsafe for navigation. A changed catalogue or additional bathymetry requires a fresh review. Each European download covered here was checked against the strict 2,000,000,000-byte total across all volumes.

## Offline validation

The [measured inputs and coverage](./coasts-956.json) record the exact generation keys and volumes. For each region the prepared and installed inventories matched. All volume and notice digests passed. The warm profiles reported zero mesh and decode calls. In [all 20 image pairs](coasts-956-visual.json) the locally prepared PNG matched the default offline installation with software Vulkan, terrain and basemap disabled. These checks apply to the listed regions only.
