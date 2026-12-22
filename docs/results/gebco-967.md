# GEBCO request replay with build 967

On December 22, 2026 a local Linux amd64 trial replayed 6 requests that failed in the earlier hosted build. The original job logs identify the exact failing CEDA URLs. The [input and response records](gebco-967.json) preserve those URLs, grouped queries, sample counts and SHA-256 digests of the individual responses and extracted crops.

| Prior job | Tile | Original failure | Matched samples per layer |
| --- | --- | --- | ---: |
| [Norway](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/51000870383/job/157459283311) | 8/140/58 | HTTP 429 | 13,248 |
| [Norway](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/51000870383/job/157459283311) | 10/574/261 | TLS EOF | 3,800 |
| [Norway](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/51000870383/job/157459283311) | 10/577/202 | HTTP 503 | 2,755 |
| [North Sea](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/51000870383/job/157459283330) | 8/144/89 | HTTP 429 | 24,960 |
| [Gulf](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/51000870383/job/157459283488) | 8/65/119 | HTTP 429 | 36,096 |
| [North](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/51000870383/job/157459283262) | 10/55/331 | HTTP 429 | 5,358 |

The [build 967](reader-967.md) relief code fetched each tile twice per layer. One request retrieved an individual tile and the other used the grouped download and native crop. A C++20 harness compared both outputs with GDAL. Each raster pair had identical dimensions and geotransform coefficients within 1e-9. All 86,217 elevations and 86,217 source type identifiers matched exactly. The native type identifier check passed for every pair. Container metadata may differ between the downloaded file and the crop.

The first local Gulf test stopped at TLS chain verification. It succeeded with the same shared library environment used by the other pilots, with certificate verification enabled.

These checks cover the listed windows only. A successful replay cannot establish that throttling will never recur. A regional pack still needs all planned inputs, zoom 12 coverage, installed provenance and an offline decode before approval.
