# Pacific round trip with Chartplotter build 956

Local Linux amd64 measurements from December 22, 2026. [Build 956](https://github.com/bareboat-necessities/bbn-chartplotter/actions/runs/51049592653/job/157618028734) used the same Git tree `1b63ac46d352e1a76ee044391c97679e8945739d` for [the pinned reader](https://github.com/bareboat-necessities/bbn-chartplotter/commit/454b01e536aefbdb38d4b09fb070f709bac06c19) and its test merge `bf2a29b7ec744d3e246db77a1400821a56fbc0aa`. The Trixie amd64 artifact ZIP matched GitHub SHA-256 `4d873e7e86176247fe8ff74c5483f65d233d8870b8b5e5abecced0388996ac09`. The [C++ writer](https://github.com/bareboat-necessities/bbn-charts-packs/tree/7113b6d5d6e9ef1a5a72fc9b25320afce4a70ded) rebuilt all six inputs. Each input digest changed from [build 955](pacific-955.md).

## Universal reader evidence

The [single reference ZIP](https://github.com/bareboat-necessities/bbn-chartplotter/actions/runs/51049592739/artifacts/17541749812) matched GitHub SHA-256 `dc44848735edefea5b6dfa5cb828fd5ea1132342009fa5288b3d40e113be8daa`. Its manifest list matched `abd8f0a9ce6a65ae2b19183a8a42bc6bb365671b1f24afb0b858ac6f63c2138b`. All four manifest digests and all 20 volume digests passed. The same artifact passed on hosted [linux-arm64](https://github.com/bareboat-necessities/bbn-chartplotter/actions/runs/51049592739/job/157622652610), [windows-amd64](https://github.com/bareboat-necessities/bbn-chartplotter/actions/runs/51049592739/job/157622652623), [windows-arm64](https://github.com/bareboat-necessities/bbn-chartplotter/actions/runs/51049592739/job/157622652660), [linux-amd64](https://github.com/bareboat-necessities/bbn-chartplotter/actions/runs/51049592739/job/157622652862). The [transport cases](https://github.com/bareboat-necessities/bbn-chartplotter/blob/454b01e536aefbdb38d4b09fb070f709bac06c19/tests/pack_reference/transport.cpp) include catalogue-supplied NOAA and OSEA regions outside the compiled examples. The [merge to main](https://github.com/bareboat-necessities/bbn-chartplotter/commit/2dbaa71ffc01028db39f9d56b30386d4ab5294ab) retained the tested Git tree.

## Vector inputs

The upstream [Japan](https://github.com/bareboat-necessities/osm-chart-tiles/releases/tag/tiles-japan-catalog-v6) catalogue matched SHA-256 `b0dd2fc586bc79eaad0a1496c09bfe738f14bc2f25db9544f7757a1cc6d572fd` and [Australia](https://github.com/bareboat-necessities/osm-chart-tiles/releases/tag/tiles-australia-catalog-v6) matched `52a0f409e95844ea380717a4c4bd3642c0a45d41807a46d61d2dd0ed85912d75`. These are the same catalogues and source generations as build 955, including Japan's 129 updated depth attachments. All four notice digests in each vector manifest matched the checked-in licence files. Preserve the ODbL database, visible credits, source change disclosures, model resolution caveats and non-navigation restrictions documented in the [source review](../december-source-review.md) and [prior input review](pacific-955.md).

| Pack | Chart IDs | Features | Compressed bytes | Installed bytes | Download s | Cold s | Warm s | Compression s | Install s | Verify s | Install peak KiB |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| osea-japan | 1,633 | 832,631 | 874,595,645 | 1,257,487,021 | 18.83 | 37.96 | 0.62 | 10.59 | 7.67 | 3.99 | 121,288 |
| osea-australia-east | 1,490 | 345,294 | 504,689,130 | 685,878,544 | 19.68 | 25.56 | 0.59 | 5.01 | 3.78 | 1.88 | 122,596 |
| osea-australia-west | 1,908 | 207,781 | 374,193,030 | 509,459,703 | 29.64 | 22.10 | 0.62 | 3.84 | 2.33 | 1.17 | 119,076 |
| osea-australia-other | 261 | 33,558 | 80,260,749 | 110,370,197 | 29.09 | 7.27 | 0.31 | 0.90 | 0.73 | 0.30 | 120,888 |

These measurements used local RAM-backed storage. Cold and warm times include the entire preparation command. All four warm profiles recorded zero decode and mesh calls. Child peak RSS from Linux wait4 can include pre-exec memory. The trials did not measure Raspberry Pi hardware.

The [installed union](pacific-956-coverage.json) matched 1,633 of 1,633 Japanese IDs and 3,582 of 3,582 Australian IDs across all five bands. The 3,659 Australian references include 77 shared IDs. All four local volumes passed SHA-256 verification against their own manifests. The vector content digests changed between builds. The [30 visual comparisons](pacific-956.json) matched the local explicit four-shade rendering and the offline installed default byte for byte. All 30 installed PNG hashes also matched build 955. The screenshots used software Vulkan without terrain or basemap.

## Virtual instructions

Each manifest declared only its own named acquisition operation with redistribution disabled, zero files, zero volumes and zero payload bytes. Excluding generator, input digest, revision and timestamp, both instructions matched build 955. The native reader acquired 550 Brazilian sheets and 104 Peruvian entries directly from providers. Relocation to a Unicode path, offline verification and removal passed.

| Pack | Provider acquisition and installation s | Installed directory bytes including registry | Offline verify s |
| --- | ---: | ---: | ---: |
| brazil-raster | 39.211 | 537,230,074 | 0.550 |
| peru-raster | 35.564 | 319,527,893 | 0.187 |

Only these [six input fingerprints](pacific-956-inputs.json) are covered. These local trials did not publish any release assets.
