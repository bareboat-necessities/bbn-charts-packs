# Chart input and installation review, 22 December 2026

The native union audit compared 33,330 regional references with 31,612 distinct chart IDs. The installed counts match all four upstream inventories. Shared revisions agree. See the [audit](chart-union-967.json) for the exact source hashes and regional assignments. The NOAA active catalogue and footprint and the three OSEA catalogues were downloaded again and matched these inputs.

The measurements use the pinned Linux amd64 generator. NOAA East comes from the [hosted installation](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/51123954534/job/157881025777). The other regions were built and installed locally. Byte counts can vary between builds. All local and installed PNG hashes were recomputed, all pairs matched and all prepared and installed inventory JSON files matched. Each European region totals less than 2,000,000,000 compressed bytes across all volumes.

| ID | References | Download bytes | Installed bytes | Image pairs | Input SHA-256 |
| --- | ---: | ---: | ---: | ---: | --- |
| noaa-east | 2601 | 2369392764 | 3586506615 | 15 | 88b8b5da2e7d0bc93cec4aad176d4dd62c8e780075269d3b3507416b873a3da9 |
| noaa-gulf | 1110 | 1032421094 | 1585882538 | 5 | 3e44f6a2186695eea036a1fdb0068c0060a187b03b6c39f151b5390a0feb5305 |
| noaa-lakes-rivers | 1662 | 1219160172 | 1878905041 | 10 | 7ba8213d18c6acb1f2fb739ee675edb1866c46a6bc555b72989c93f4be59d262 |
| noaa-north | 1193 | 1742437092 | 2469372736 | 5 | cf2dd74e125391858e059ebd4392c4085271a2085eea665aaac04497edb0d938 |
| noaa-pacific | 444 | 358019698 | 532846064 | 5 | 87271dd638bae3525abaa271259bf2303af0b3b6e77229a0f4561079a7157965 |
| noaa-west | 925 | 876234462 | 1291459583 | 5 | e80c07941604cce917698e1f9923ca7946ee98cb817ee1b5b0d3260b9ffc7c24 |
| osea-australia-east | 1490 | 504266856 | 685988946 | 10 | fc3355fb9d2e96cdb2038f66248e27a2bdb4e693658d37223ce2058fd2b505a6 |
| osea-australia-other | 261 | 80297943 | 110402582 | 5 | a03743a25ad7aa21d35485d755e5c838c7714652132d1d25e179fdd922d029dd |
| osea-australia-west | 1908 | 374258374 | 509750041 | 5 | d3a5b1244da71d4d65f0f0e82cb6eb1a1f892a57e8070c2f19ea69eee2aafe07 |
| osea-europe-britain | 3942 | 1612789598 | 2206596315 | 5 | 150d2586491eb348964b8490e12c12fb3ebb34bdce368e5ef79b7c4057cd2a7b |
| osea-europe-finland | 2984 | 1830138204 | 2532408900 | 10 | 96140dc610ea5b033d9a8e5588f922c0f52f1d588feb1376d590a149f49b05dd |
| osea-europe-north-sea | 444 | 1607866526 | 2309223834 | 5 | 6c2ef80d904fc97df45c01e57f9bc52e9aa8c7435259e1f5dc29cc130d0aefee |
| osea-europe-norway | 2873 | 1960631312 | 2723525673 | 10 | 2adfb57ec17ad4af4fcdbea9f14f6abe89149020cce88ccc881a5ef50ec57483 |
| osea-europe-southeast | 2497 | 1298278720 | 1781849824 | 15 | 376c76a6ae6897f8f9de485114f55457e5ec1c5376b82d18ce2f142e51b2e496 |
| osea-europe-southwest | 5702 | 1588565787 | 2177915192 | 5 | 8aef33153b416e819d9560a66b7272743e784423cf8f3f9e70075c501586fbf1 |
| osea-europe-straits | 1661 | 1758037733 | 2419459265 | 5 | d333c38549cb0f4f37d4a84f623c7c963c7d3fbb259b3724855a2efb711b70f2 |
| osea-japan | 1633 | 875658652 | 1257662971 | 10 | 3462b55b2e72cd246c0f9343fbad988dc38c1832fc31ed8b5123ae72b225105a |

All 130 image pairs passed. Each NOAA manifest also passed offline refusal checks for missing recipient consent and a changed agreement before extraction. Preserve the full NOAA agreement, origin and modification disclosure. For OSEA retain the ODbL notices, credits for all depth inputs, and the [Dutch review](dutch-rws-72.md). See [source conditions](../redistribution.md). This review covers only the listed vector inputs. Regional terrain requires separate evidence.

Unofficial evaluation data. Not for navigation.
