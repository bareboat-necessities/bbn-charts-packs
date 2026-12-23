# Pacific OSEA shoreline change on 22 December 2026

[Upstream PR 75](https://github.com/bareboat-necessities/osm-chart-tiles/pull/75) moved the three broad chart bands to finer shorelines, and both Pacific catalogues were replaced on December 22. We compared each with the [preceding reviewed snapshot](pacific-inputs-967.md), read back from the public BBN packs and matched to its reviewed SHA-256.

| Collection | Tiles | Geography archives | Geography bytes | Depth archives | Depth bytes |
| --- | ---: | ---: | ---: | ---: | ---: |
| Australia | 2,017 | 76 | 81,370,841 | 414 | 9,768,941 |
| Japan | 908 | 31 | 85,574,545 | 129 | 2,730,575 |

* Overview, General and Coastal now use the OSMSHP Low, Medium and High levels in place of Crude, Low and Medium. The unused Crude level is no longer listed. Every remaining shoreline component keeps its reviewed 2024.4 identity.
* Tile IDs, coverage and feature counts are identical. Geometry changed in 392 Australian and 163 Japanese tiles, all in those three bands. All Approach and Harbor tiles and archives are unchanged.
* Every depth reference is identical, including its hash, size, source and datum. The source registry, regional source inventory and hydrography records, with their terms and attribution, are also identical.

We downloaded all 650 archives and matched each length and SHA-256 to the new catalogues. The [input report](pacific-inputs-75.json) lists the 33 upstream tags.

No new source or licence is introduced, so the existing [source terms](../redistribution.md), [depth reviews](pacific-and-iwls.md), [shoreline review](shoreline-967.md) and [attributions](../../LICENSES/OSEA-NOTICES.md) continue to apply. The provider pages for NIED were not read again. Use for context only. **Not for navigation.**

* Australia v6 SHA-256 `601c7e4d94a703b2d488f655bab71219257ce28246e41f8d0b7286d502e5c7a6`
* Japan v6 SHA-256 `f2f7cc6eb0b28b0a3b181303e2dfc52b708d420f965ba48c0a88f47634b3ef72`

This review covers source inputs only. Packs built from the earlier snapshots stay public until every pack that shares these catalogues has a new build and its own approval. Regional terrain approvals bound to the earlier snapshots are removed from the current ledger entry. Their [review records](staged) remain.
