# Pacific OSEA input change on 22 December 2026

[Upstream run 51091039517](https://github.com/bareboat-necessities/osm-chart-tiles/actions/runs/51091039517) rebuilt both catalogues on the same revision as the [Dutch grid update](europe-72.md). Comparing them to the [previous snapshot](pacific-963.md) showed no change in geography archives, tile records excluding depth, or the source registry excluding processing fingerprints. The comparison includes source hashes, terms, attribution and datum fields. All 543 depth attachments have new identities. Previously reviewed BBN payloads do not cover this change.

| Collection | Reader IDs | Geography archives | Geography bytes | Depth archives | Depth bytes |
| --- | ---: | ---: | ---: | ---: | ---: |
| Australia | 3,582 | 76 | 79,298,955 | 414 | 9,768,941 |
| Japan | 1,633 | 31 | 84,172,760 | 129 | 2,730,575 |

Rehashed each of the 650 archives against the new catalogues and matched each URL, SHA-256 and length to the public GitHub upload metadata. The [input report](pacific-inputs-967.json) identifies all 33 upstream tags. The native reader opened both catalogues and verified modeled depth. Keep the [previous source terms](../redistribution.md) and [attributions](../../LICENSES/OSEA-NOTICES.md) with the corresponding data. Use for context only. **Not for navigation.** New pack approvals require fresh installed inventory, hash and visual checks.

* Australia v6 SHA-256 `c1b3c97a06002deb8a5e81f62e25e2938ee0ae0a21b3b0747c86e9b846f83dd8`
* Japan v6 SHA-256 `536bea488fff1e567b1a96abb7399fd660b36c742338b01e89d865fd47255e4f`
