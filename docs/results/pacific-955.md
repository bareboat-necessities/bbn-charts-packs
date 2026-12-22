# Pacific round trip with Chartplotter build 955

These are non-publishing local Linux amd64 measurements on December 22, 2026. [Build 955](https://github.com/bareboat-necessities/bbn-chartplotter/actions/runs/51046034617/job/157605962008) used the same Git tree `c0deba0e981f639d12a3f1d3ae2d8125abb92eb8` for [PR head e178f51](https://github.com/bareboat-necessities/bbn-chartplotter/commit/e178f51c0ef6cecf151d4d6e37a302008a7511cc) and its test merge `b16ca6b2282ff735ceebc870ccee3d300a807a21`. The Trixie amd64 package artifact ZIP matched GitHub SHA-256 `bee052f43d5e15301e7ceb6b0c4a768ecce9f0f958127430656ee151d0340b9d`. The C++ pack writer used [this staging revision](https://github.com/bareboat-necessities/bbn-charts-packs/tree/040e7760a430793edcfc9150c5ab50f9d58cfab7).

## Universal reader check

The [single reference artifact](https://github.com/bareboat-necessities/bbn-chartplotter/actions/runs/51046034616/artifacts/17542720245) ZIP matched SHA-256 `368ac500eba069503c0962974fbf788ccbe1481b89e0422974b1fa055afcc405`. The manifest list matched `cfb791c56053bde3cbc135f52479289eb4a9f82cffb04a68a2438d5a8c4e182d`. All four manifest hashes and 20 volume hashes passed. The [hosted jobs](https://github.com/bareboat-necessities/bbn-chartplotter/actions/runs/51046034616) passed on native Linux and Windows, amd64 and arm64. The transport tests included NOAA and OSEA regions outside compiled names. No Raspberry Pi timing was taken.

## Vector inputs

The Japan catalogue changed from the [prior review](pacific-and-iwls.md) to SHA-256 `b0dd2fc586bc79eaad0a1496c09bfe738f14bc2f25db9544f7757a1cc6d572fd`. All 908 base tiles and 31 source packs matched. Processing hashes and all 129 depth attachments changed. The three [NIED](https://kiyuu.bosai.go.jp/GtTM/) inputs and [GEBCO](https://www.gebco.net/data-products/gridded-bathymetry/terms-of-use) source grid hashes, attribution, licence, datum and non-navigation flags were unchanged. Keep the original credit, change disclosure, resolution caveats and restrictions. Australia matched the reviewed catalogue `52a0f409e95844ea380717a4c4bd3642c0a45d41807a46d61d2dd0ed85912d75`. This check does not approve other generation inputs.

| Pack | Installed chart IDs | Features | Compressed bytes | Installed bytes |
| --- | ---: | ---: | ---: | ---: |
| osea-japan | 1,633 | 832,631 | 875,168,458 | 1,257,446,061 |
| osea-australia-east | 1,490 | 345,294 | 504,730,776 | 685,944,080 |
| osea-australia-west | 1,908 | 207,781 | 374,369,690 | 509,394,167 |
| osea-australia-other | 261 | 33,558 | 80,252,409 | 110,374,293 |

The [union check](pacific-955-coverage.json) verified all 1,633 Japanese and 3,582 Australian IDs in five scale bands. Australia had 3,659 references with overlap. Each local volume matched its manifest SHA-256. The renderer ran headlessly with software Vulkan. All [30 image pairs](pacific-955.json) matched between explicit four-shade local charts and default offline rendering after installation. The installed PNG hashes also matched [the earlier images](pacific-950.jpg). No chart preparation messages appeared in the installed screenshot logs. Basemap and terrain were disabled for these comparisons.

## Virtual instructions

Both manifests declared zero volumes, files and payload bytes. Each permitted only its own named provider operation with redistribution disabled. Excluding generator, input digest, revision and timestamp, the instructions matched build 953. Local provider acquisition and installation covered the 550-sheet Brazilian snapshot and 104 Peruvian entries. Relocation to a Unicode path, offline verification and removal passed.

| Pack | Provider acquisition and installation s | Installed directory bytes including registry | Offline verify s |
| --- | ---: | ---: | ---: |
| brazil-raster | 38.732 | 537,230,093 | 0.515 |
| peru-raster | 36.754 | 319,527,893 | 0.161 |

The [pilot fingerprints](pacific-955-inputs.json) belong only to this build. Rebuild and review the fresh inputs for any subsequent pin.
