# Verify all seven European vector regions with build 956

On December 22, 2026 the [native pack writer](https://github.com/bareboat-necessities/bbn-charts-packs/tree/7113b6d5d6e9ef1a5a72fc9b25320afce4a70ded) ran on local Linux amd64 with [Chartplotter build 956](pacific-956.md). These are local round trips on RAM-backed storage. No physical Raspberry Pi measurements or public release assets are represented here.

| Pack | Chart IDs | Features | Compressed bytes | Installed bytes | Download s | Cold s | Warm s | Compression s | Install s | Verify s | Install peak KiB |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| osea-europe-britain | 3,762 | 1,134,563 | 1,553,060,931 | 2,124,480,553 | 11.94 | 53.31 | 1.83 | 16.93 | 12.93 | 4.87 | 170,180 |
| osea-europe-finland | 2,984 | 993,477 | 1,714,617,255 | 2,331,523,050 | 9.97 | 51.94 | 1.54 | 16.71 | 10.88 | 4.87 | 169,232 |
| osea-europe-north-sea | 444 | 1,326,041 | 1,585,836,234 | 2,276,257,656 | 13.16 | 47.35 | 0.98 | 15.74 | 10.94 | 5.17 | 175,076 |
| osea-europe-norway | 3,068 | 1,235,103 | 1,964,201,402 | 2,640,084,378 | 12.46 | 57.31 | 1.29 | 18.82 | 17.60 | 7.59 | 69,236 |
| osea-europe-southwest | 5,702 | 1,211,639 | 1,528,721,989 | 2,088,834,473 | 14.17 | 58.52 | 2.30 | 16.88 | 12.78 | 5.60 | 172,556 |
| osea-europe-straits | 1,637 | 1,135,500 | 1,640,428,059 | 2,231,375,283 | 13.11 | 51.68 | 1.11 | 15.76 | 10.47 | 4.88 | 168,696 |
| osea-europe-southeast | 2,497 | 792,897 | 1,182,970,119 | 1,588,808,421 | 16.34 | 35.93 | 1.19 | 11.24 | 8.03 | 3.65 | 176,596 |

Download time covers acquisition and source checks. Cold and warm times include the full preparation command. Wait4 peak RSS can include the generator's pre-exec memory. It does not isolate installer allocations.

## OSEA Europe review

The [v6 catalogue](https://github.com/bareboat-necessities/osm-chart-tiles/releases/tag/tiles-europe-catalog-v6) matched the reviewed SHA-256 `0c4ffdc7812034704408fb9fed7937c6720344aec3e0afa5d204c937b8b73e38`. Its hydrographic inventory lists only the interpolated historical HE622 grids [972152](https://doi.pangaea.de/10.1594/PANGAEA.972152) and [972153](https://doi.pangaea.de/10.1594/PANGAEA.972153). Both records specify CC BY 4.0. Keep the [authors, original DOIs, MSL, survey dates and processing notices](../../LICENSES/OSEA-NOTICES.md), preserve visible OSM credit and keep the adapted geographic database available under ODbL 1.0. These data are unsafe for navigation. A changed catalogue or additional bathymetry requires a fresh review. Each European download covered here was checked against the strict 2,000,000,000-byte total across all volumes.

## Offline validation

The [measured inputs and coverage](./europe-956.json) record the exact generation keys and volumes. For each region the prepared and installed inventories matched. All volume and notice digests passed. The warm profiles reported zero mesh and decode calls. In [all 55 image pairs](europe-956-visual.json) the locally prepared PNG matched the default offline installation with software Vulkan, terrain and basemap disabled. These checks apply to the listed regions only.

## European union and size gate

The [native union audit](europe-956-coverage.json) matched 19,281 of 19,281 eligible IDs across all five bands. The 20,094 installed regional references include 813 overlaps. Across all seven logical selections, the volume sizes totalled 11,169,835,989 bytes and the installed payloads totalled 15,281,363,814 bytes. The largest selection was Norway, 35,798,598 bytes below the decimal limit. These observations cover the recorded snapshot only. Repeat the size gate on every production candidate. Southeast was previously reviewed in [the first coastal trial](coasts-956.md).

Norway's first compression process was killed on the RAM-backed workspace. We retained the prepared payload and the recorded generation inputs. We resumed with the same native package command and Zstandard level 9, set a 256 MiB volume limit and released consumed scratch data as the writer and reader finished with it. All eight pilot volumes passed independent SHA-256 checks before installation. We ran the same native inventory and image comparators against the installed data. Norway's installation time includes this local scratch cleanup. The writer splits the compressed byte stream after encoding. No platform-specific data variants are needed. Production uses its standard volume limit and must verify the actual release files separately.

## Separate offline installation trials

The figures in the table come from the writer's child processes. To check how process memory affects the measurement, we also launched the CLI from a small native timing harness. All files stayed on local RAM-backed storage.

- **Straits** started with an empty cache and the separate, verified official IHO ZIP beside the manifest. The CLI installed the 2,231,375,283-byte pack in 15.39 seconds with peak RSS 123,372 KiB. It verified in 4.89 seconds after a move to a Unicode path. It created the three shared palette atlases. The catalogue and its artwork are excluded from the BBN release.
- **Britain** exposed an interrupted activation issue in a separate cold test without the IHO dependency. Providing the catalogue afterwards left only 1,844,224,000 bytes free. The original reader incorrectly requested the full 2,124,480,553-byte installation again. A local harness using the [patched pack manager](https://github.com/bareboat-necessities/bbn-chartplotter/pull/236) verified and activated those same files in 5.63 seconds without the volume. Build 956 verified the relocated pack in 5.99 seconds.
- **North Sea** passed installation and verification, then the first installed Amsterdam tilted screenshot process exited early after Vulkan initialization. We retained the local image hashes and the original volume. A new offline install of that exact volume took 14.52 seconds with peak RSS 69,312 KiB. Verification took 6.18 seconds. After releasing the compressed scratch file, all five installed Amsterdam views passed a fresh comparison with the same snapshot code. The cause of the original process exit was not established.
