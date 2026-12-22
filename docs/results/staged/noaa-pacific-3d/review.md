# NOAA Pacific regional terrain

Reviewed on December 22, 2026 for the exact [manifest](noaa-pacific-3d.manifest.json) from [regional job 157989908387](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/51153203421/job/157989908387). The [public catalogue](https://github.com/bareboat-necessities/bbn-charts-packs/releases/download/catalog-v1/catalog.json) determines availability.

## Coverage and installed data

The zoom 0 through 12 mask contains 823,450 tiles, including 613,472 at zoom 12. All thirteen counts and the tile index matched an independent calculation using the job's [source tree](https://github.com/bareboat-necessities/bbn-charts-packs/tree/860cebf309d756bcfa228161d557e2f6caca8228). The reader decoded all tiles offline. The [installed database report](installed.json) matches the manifest for all 27 source, edition and datum combinations, including blends. The [completion record](verified.txt) identifies this pack.

The pinned exporter planned 553,079 distinct input requests from 57,209 windows. It completed that request set and verified 123,580 registered regional inputs. Not all providers have coverage in every window. The NOAA North, Pacific and West, OSEA Japan and OSEA Australia Other neighbour selections matched the 4,450 prepared chart identities and revision fingerprints in the [chart validation reports](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/51160676243). The active NOAA catalogue, footprints, Australian and Japanese catalogues and shoreline snapshot match the public chart and basemap releases.

## Source review

* NOAA National Centers for Environmental Information (2023), [Coastal Relief Models](https://doi.org/10.25921/5ZN5-KN44), accessed December 22, 2026. The [Hawaii volume](https://www.ncei.noaa.gov/products/coastal-relief-model) is volume 10, 2023, one arc-second, WGS84, mean sea level. The provider reports a combined 2023 and 2025 edition label. The installed regional datum is Hawaii MSL. Only public NOAA CRM data are covered by this review. NOAA provides no warranty. **Do not use for navigation.**
* The [GEBCO 2026 grid](https://doi.org/10.5285/4f68d5c7-45eb-f999-e063-7086abc036fa) is resampled and blended under the [GEBCO grid terms](https://www.gebco.net/data-products/gridded-bathymetry/terms-of-use). Repeated GEBCO labels in the report preserve multiple contributions. Blended visual sea level cannot establish safe clearance.
* The 2021 AWS inputs are [Copernicus GLO-30 Public and GLO-90](https://registry.opendata.aws/copernicus-dem/), including EGM2008 heights. The adapted-product notices and liability warnings in the [release notices](../../../release-notices.md) apply. The report contains no restricted Copernicus product or other elevation provider.
* The archive contains prepared terrain and notices. The [Australian and Japanese source review](../../pacific-inputs-967.md), [shoreline review](../../shoreline-967.md), [OSM and OSEA credits](../../../../LICENSES/OSEA-NOTICES.md) and [terrain credits](../../../../LICENSES/TERRAIN.md) apply to the overlapping source selections. All embedded notice digests matched. The [NOAA ENC agreement](../../../../LICENSES/NOAA-ENC.txt) must be accepted before access. The native reader passed the missing-consent and altered-agreement refusal tests with this manifest.

## Integrity and timing

The [report archive](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/51153203421/artifacts/17597905754) matched SHA-256 `52f9a7ae0af6b32d6a75a925f7e23695d7ae7d739c16430a7564653921f1a3cd`. The generator checked the local volume before staging. Both uploaded assets matched the GitHub draft inventory by name, size and SHA-256.

| Asset | Bytes | SHA-256 |
| --- | ---: | --- |
| Manifest | 10,080 | `4843a927904d3ea29fd0ec3f7dd321b908a5962e7ea9e341f2052221a8f32be8` |
| Volume 001 | 1,407,037,851 | `cc75d8fce949e8aa787d0353e091a8ffd8b2fcdcb19c1968d5b1bb7d98c129e0` |

On hosted Linux amd64, acquisition took 1,668.42 seconds, input verification 265.79 seconds, composition 2,688.14 seconds and compression 16.44 seconds. Offline installation of 2,071,112,332 bytes took 6.21 seconds with 57,840 KiB peak resident memory. Verification took 3.36 seconds and full offline decoding 17.18 seconds. Physical Raspberry Pi performance remains unmeasured.
