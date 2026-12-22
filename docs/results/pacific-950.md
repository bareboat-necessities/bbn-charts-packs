# Pacific visual comparisons on build 950

![Six regions in five views](pacific-950.jpg)

Local Linux amd64 pilot with the [Trixie build](https://github.com/bareboat-necessities/bbn-chartplotter/actions/runs/51028404825/job/157545902854) from [abc5c20](https://github.com/bareboat-necessities/bbn-chartplotter/commit/abc5c2055f510b4a9b089b0e2b9145d5f54d220c). The pack generator used [68ab6f6](https://github.com/bareboat-necessities/bbn-charts-packs/tree/68ab6f6e6455f349a46a7f3fa298bc2d99c73490) with the reader pin set to this tested commit in a separate working copy. These are candidate measurements only.

The [30 before and after image pairs](pacific-950.json) all matched by SHA-256. Each original was 960 × 640. The preview above is a reduced JPEG of the installed side. The local renderer used explicit four-shade settings. The installed renderer used defaults. The tests disabled relief and the world basemap. The offline logs had zero chart preparation messages. The rotated Cocos image shows the edge of chart coverage with this isolated pack. Matching hashes demonstrate equivalence with local generation, not independent validation of the source cartography or safety.

The initial X server could not open a local socket. The successful run used Mesa llvmpipe with a local SDL headless Vulkan surface adapter for both render paths. It changed window creation and surface attachment only. The chart renderer, installer and generated assets were unchanged.

| Region | Chart references | Features | Download bytes | Installed bytes | Matching views |
| --- | ---: | ---: | ---: | ---: | ---: |
| Japan | 1633 | 832631 | 875551077 | 1257499299 | 10 |
| Australia East | 1490 | 345294 | 504852910 | 685604112 | 10 |
| Australia West | 1908 | 207781 | 374305729 | 509422839 | 5 |
| Australia Other | 261 | 33558 | 80262542 | 110370197 | 5 |

The [native inventory audit](pacific-950-coverage.json) matched all 1,633 Japanese and 3,582 Australian IDs, including five usage bands in each collection. All four volume checksums matched. The [universal reader workflow](https://github.com/bareboat-necessities/bbn-chartplotter/actions/runs/51028404810) passed on hosted Linux and Windows amd64 and arm64. Its single synthetic reference archive had SHA-256 `ae95969580825649146843f7d79da845d24cc9e99fcd74e2cd423d14295ec1bb`. This local check also rehashed its four manifests and 20 volumes.

The Brazil and Peru instruction-only trials included provider acquisition. Brazil took 37.846 s to install and 0.706 s to verify. Peru took 36.793 s to install and 0.187 s to verify. Both passed after relocation to Unicode paths and were removed independently.

**Evaluation only. Not for navigation.** See [full source credits, licences and changes](../../LICENSES/OSEA-NOTICES.md), [OpenStreetMap contributors](https://www.openstreetmap.org/copyright), [bathymetry inputs](pacific-and-iwls.md) and [restrictions](../redistribution.md).
