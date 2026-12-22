# Pacific inputs and Canadian verification, December 22, 2026

## Modelled depth sources

Reviewed the [Japan catalogue](https://github.com/bareboat-necessities/osm-chart-tiles/releases/download/tiles-japan-catalog-v6/catalog.json) with SHA-256 `1ee708c254f32a01f142b9289fa59cfef95ad7064ce6c09c616ab9b4e6046638` and the [Australia catalogue](https://github.com/bareboat-necessities/osm-chart-tiles/releases/download/tiles-australia-catalog-v6/catalog.json) with SHA-256 `52a0f409e95844ea380717a4c4bd3642c0a45d41807a46d61d2dd0ed85912d75`. Recheck the complete catalogue fingerprint after each upstream publication.

[N. Chikasada (2020), NIED, Global tsunami Terrain Model](https://doi.org/10.17598/NIED.0021) distributes the three regional subsets under [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/). The [project page](https://kiyuu.bosai.go.jp/GtTM/) identifies the Cabinet Office and GEBCO 2019 inputs. Retain credit, license, dataset links and modifications. These grids combine resampled inputs of varying resolution on a nominal two arc-second lattice. The native vertical datum is unspecified. OSEA clips the data, resamples and derives contours and ranges. No vertical conversion or measured soundings are implied. No navigational use or source endorsement.

The [Australian source review](../december-source-review.md#australian-osea-v6-inputs-on-22-december) still applies to the same three grid hashes. Keep separate attribution for the [GEBCO 2026 grid](https://doi.org/10.5285/4f68d5c7-45eb-f999-e063-7086abc036fa) in both regions, including changed sign and resampling. Preserve the [distributed credits and restrictions](../../LICENSES/OSEA-NOTICES.md). These are approvals of specific OSEA derivatives only. The raw grid and processing hashes below are the catalogue declarations. Local tests checked downloaded OSEA data, without independently downloading the original grids.

| Input | Declared source SHA-256 | Processing SHA-256 |
| --- | --- | --- |
| ga-australia-2026 | `4f1409ce9edcd451a850611791c300eeb383d905ce48fa1823a9b8ca5e6ddec6` | `eb330787236b1459a5e9915eb6b42e2283acf781b76ab8a1daf201297c8adfe5` |
| ga-perth-2026 | `a8d2b62d9d530042c00d7520e09e57defe6109d00300fa34cf6dbcc40843aeb9` | `30110421d0bc1468b3c541d3a2e57a7af7a95acba36a51f53baafe20c2e7f9cc` |
| gebco-2026-australia | `145618156590f79021fb179084c5f03a958cf09ee3e5843dc30977ea87b8e7d2` | `299e318134b3bb1227ab2a05b1fe4a29f318948f6eb14665f302d8d4778880ce` |
| gebco-2026-japan | `0806f3c91426fc9f8cf4ae73bd64511f02f4964c494aa3160a8101ff99e4cc8a` | `7b4cbbfb2940135fdbd2798cb2e4c5c32fb6c23db1603a54274ab6d85e8e61a4` |
| nied-eastJapan-2020 | `c7fc32f52d002eac159be5495cd54c2d0d835916dd591612a7bbb0579a7c8b25` | `f904e4b224e7f88546e9fd7082493dd160836a97cd32499133bccda5731474d6` |
| nied-japanSea-2020 | `7b06e3523a7c620e3ff89de344c83f7b4ee92df28542e55dcbbebb4578cfa3b9` | `d751b20a011e4faa84fc31579f16cb3c54230c3b04df662bd923b3a9a08ec4f5` |
| nied-nankaiTrough-2020 | `ef67ea90fcf8baea2a098db81e37515f75fcaea9c054c65e2a89b723fd1b72e3` | `5189f2d712de853fffb4f0f22dcb924ed88a52a3798f8e0af2d5314d48722a8f` |

The native regional selection also includes Japan in NOAA North and Pacific relief, plus Australia in NOAA Pacific relief. Require the same source reviews for these overlaps. An individual pack approval still requires matching build and installation evidence.

A Linux amd64 test with reader 66ebf8f reopened and verified Japan with all 1,633 charts in five bands. The source transfer was 87,593,173 bytes. The 832,631 features yielded 874,954,254 compressed bytes and 1,257,499,299 installed bytes. This was a local pilot before the IWLS inventory check was added.

## IWLS

Checked all four paragraphs of [CHS clause 10](https://www.tides.gc.ca/en/licence-agreement) against the stored template hash after removing the surrounding quotation marks and HTML markup. The publisher's substitution of Bareboat Necessities yielded an exact match for [the shipped notice](../CHS-NOTICE.txt) with SHA-256 `909a9631b21f7f83c4472acdedb84a415815daa47d57b3bf33357df656e684a2`. Preserve CHS rights, non-endorsement and the prohibition on navigation, sale and commercial use. This notice check does not approve a particular forecast database.

For December 22 through March 22 UTC, a focused native hydro test stored 12,961 ten-minute samples at 00490 and kept 04380 indexed with an explicit unavailable reason. Diana Bay returned empty WLP arrays for the full three 30-day windows and both halves of each. The exporter must reject incomplete windows, active sites without data and network errors. Check each unavailable entry against the pinned inventory before and after installation. The full NOAA and CHS run remains a separate requirement.

## Rebuilt vector packs

Local Linux amd64 pilots used the [same staged generator inputs](https://github.com/bareboat-necessities/bbn-charts-packs/tree/9d2a470fe2830846f53283ad168681de23d2794d) with the [66ebf8f reader and hosted platform evidence](reader-66ebf8f.md). Each candidate passed installation and verification. Rehashing each single volume matched the manifest. Each manifest identifies four shards, four shades, a portable little-endian format and the reviewed OSEA notice. The native union audit matched all 3,582 Australian IDs across five bands, with 77 consistent overlaps among 3,659 references. All 1,633 Japanese IDs matched across five bands.

| Pack | Charts | Features | Compressed bytes | Installed bytes | Generator input SHA-256 |
| --- | ---: | ---: | ---: | ---: | --- |
| osea-australia-east | 1490 | 345294 | 504462909 | 685276432 | `9c77af8fe8a6b2d06a94679af84a732c9537da20f5dcd8547f6d9a19cf4cdb0d` |
| osea-australia-other | 261 | 33558 | 80181901 | 110271893 | `7fd574b716478b9a52b840303f770b900350d1ac953a62157f176175948f33d3` |
| osea-australia-west | 1908 | 207781 | 374394858 | 509422839 | `e2695b3e3c1e293a61a045af80db35f551ed3ece325d22e9762e5b04c3080b58` |
| osea-japan | 1633 | 832631 | 874985971 | 1257626275 | `0814ad9758288ba19a18e7b63a8394f375915c6c093dd4423bc21d6b8d630a70` |

The table covers source and redistribution review for these specific inputs on 66ebf8f. It does not cover a different Chartplotter commit, different catalogue, a public release or the terrain packs. The pilot used the environment TLS trust store and did not run the CI image comparisons. The hosted workflow must still pass validation. Each released volume needs its own final SHA-256 and size check.
