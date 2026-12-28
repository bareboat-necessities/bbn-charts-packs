# European OSEA 7 catalogue review, 28 December 2026

[Polish coverage](https://github.com/bareboat-necessities/osm-chart-tiles/pull/100) and [other waterways](https://github.com/bareboat-necessities/osm-chart-tiles/pull/101) extend the European detail grid. This review uses the [published catalogue](https://github.com/bareboat-necessities/osm-chart-tiles/releases/download/tiles-europe-catalog-v7/charts.json.zst) from [the scale band run](https://github.com/bareboat-necessities/osm-chart-tiles/actions/runs/52244168770).

* The SHA-256 of the compressed catalogue changed from `fd2f3316289b453532aa65950899e04eba63df82e77f4b01a5df5da85b0a9490` to `3638ef3602567bc10365ec04ed946225939f89b666265f9f776f993e0a7130fc`.
* The new generation is `04ba95c4fb0e783b069b4371ead0a6758297c04455c7ff3f6eb9a1a83fdaae69`.
* The complete hydrography registry matches [the previous review](depth-sources-76.md) across all 81 entries, including licences, restrictions, source digests, processing and datum information. The attribution and chart format are unchanged. The existing source conditions and navigation warnings still apply.

## Coverage

The native coverage planner found 19,474 distinct chart views. It retained all 19,283 existing views and added 15 coastal views and 88 paired Approach and Harbor cells. Every one of the 387 listed destination entries has B4 and B5. The checks compare cell identities and assignments. They do not assess survey quality or navigability.

| Chart pack | Previous references | New references | Added |
| --- | ---: | ---: | ---: |
| `osea-europe-britain` | 3344 | 3358 | 14 |
| `osea-europe-finland` | 1872 | 1900 | 28 |
| `osea-europe-north-sea` | 444 | 519 | 75 |
| `osea-europe-norway` | 1378 | 1378 | 0 |
| `osea-europe-norway-north` | 3455 | 3455 | 0 |
| `osea-europe-southeast` | 2497 | 2557 | 60 |
| `osea-europe-southwest` | 5702 | 5708 | 6 |
| `osea-europe-straits` | 1369 | 1422 | 53 |

A cell may intersect more than one region. Each pack must install both views of every assigned detail cell. All eight vectors and their eight relief companions share one European source digest. Their previous build approvals apply only to the previous edition. The live catalogue stays available while the replacement reports are verified.
