# Pack v5 production measurements

The [chart workflow](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/52386741288) and [regional terrain workflow](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/52386741077) produced these candidates. The [December 28 baseline](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/52287577433) covers the same selections. Check the [public catalogue](https://github.com/bareboat-necessities/bbn-charts-packs/releases/download/catalog-v5/catalog.json) for availability.

## Download and installed sizes

Download totals count volume bytes. Installed totals use manifest file lengths, excluding filesystem allocation overhead and user caches. The two virtual raster entries carry instructions only. NOAA lists and the Japan catalogue changed between builds, so the comparison includes source changes.

| Group | Previous download | v5 download | Saved | Previous installed | v5 installed | Saved |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| Vectors | 28,095,249,898 | 24,268,983,787 | 13.62% | 52,153,839,380 | 36,411,835,253 | 30.18% |
| Regional terrain | 12,781,952,744 | 6,340,336,315 | 50.40% | 23,099,527,098 | 8,733,188,026 | 62.19% |
| World terrain | 609,312,335 | 383,595,969 | 37.04% | 956,665,984 | 527,249,536 | 44.89% |
| World shapes | 1,213,517,011 | 1,213,517,001 | 0.00% | 1,294,000,912 | 1,294,000,912 | 0.00% |
| Harmonics | 1,737,101 | 1,737,101 | 0.00% | 7,958,517 | 7,958,517 | 0.00% |
| All entries | 42,701,769,089 | 32,208,170,173 | 24.57% | 77,511,991,891 | 46,974,232,244 | 39.40% |

## Per-pack measurements

Sizes are bytes. Build seconds span the UTC revision time through manifest generation, with one-second precision. This includes preparation and compression after source selection. Separate columns show the native installation and offline verification on Linux amd64. Verification excludes the additional full terrain decode. A dash indicates that no comparable measurement was available. Jobs ran in parallel, so adding these times will overstate elapsed time.

| Pack | Download | Installed | Prior build s | v5 build s | Install s | Verify s |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| brazil-raster | 0 | 0 | — | — | — | — |
| noaa-east | 2,481,142,634 | 3,821,955,365 | 1,335 | 1,218 | 24.69 | 12.67 |
| noaa-east-3d | 239,687,425 | 322,541,212 | 557 | 451 | 1.30 | 0.68 |
| noaa-gulf | 1,075,757,397 | 1,677,040,229 | 464 | 388 | 13.84 | 5.82 |
| noaa-gulf-3d | 63,728,732 | 87,239,311 | 249 | 202 | 0.28 | 0.24 |
| noaa-lakes-rivers | 1,276,625,468 | 2,002,248,036 | 321 | 526 | 8.36 | 8.06 |
| noaa-lakes-rivers-3d | 159,091,323 | 217,263,897 | 630 | 466 | 1.69 | 0.32 |
| noaa-north | 1,862,777,326 | 2,704,815,125 | 984 | 1,218 | 10.61 | 9.18 |
| noaa-north-3d | 1,265,260,708 | 1,867,780,624 | 1,818 | 2,415 | 17.46 | 3.43 |
| noaa-pacific | 375,961,909 | 569,614,757 | 187 | 149 | 4.91 | 2.86 |
| noaa-pacific-3d | 810,497,097 | 1,079,857,769 | 665 | 915 | 5.24 | 2.13 |
| noaa-west | 928,948,100 | 1,403,662,007 | 359 | 295 | 5.90 | 5.16 |
| noaa-west-3d | 190,879,018 | 259,417,387 | 416 | 339 | 2.32 | 0.48 |
| osea-australia-east | 682,557,879 | 1,020,394,130 | 185 | 216 | 4.46 | 2.77 |
| osea-australia-east-3d | 93,873,385 | 127,128,531 | 247 | 189 | 1.15 | 0.22 |
| osea-australia-other | 164,178,757 | 252,091,591 | 45 | 34 | 2.35 | 0.65 |
| osea-australia-other-3d | 905,024,349 | 1,210,072,356 | 1,218 | 1,228 | 10.01 | 2.04 |
| osea-australia-west | 713,006,526 | 1,147,396,507 | 175 | 230 | 5.96 | 5.45 |
| osea-australia-west-3d | 125,971,078 | 169,377,067 | 316 | 363 | 0.63 | 0.41 |
| osea-europe-britain | 1,741,269,780 | 2,651,247,545 | 329 | 453 | 15.38 | 12.93 |
| osea-europe-britain-3d | 163,676,915 | 219,051,442 | 434 | 242 | 1.82 | 0.43 |
| osea-europe-finland | 1,733,985,264 | 2,620,098,323 | 560 | 494 | 22.85 | 7.64 |
| osea-europe-finland-3d | 247,113,290 | 336,503,522 | 766 | 905 | 1.35 | 0.73 |
| osea-europe-north-sea | 1,943,391,428 | 2,986,713,769 | 1,474 | 881 | 10.68 | 11.72 |
| osea-europe-north-sea-3d | 34,180,507 | 46,952,060 | 332 | 175 | 0.50 | 0.14 |
| osea-europe-norway | 1,609,470,493 | 2,346,629,496 | 502 | 644 | 7.39 | 7.96 |
| osea-europe-norway-3d | 48,594,592 | 66,514,176 | 411 | 171 | 0.76 | 0.18 |
| osea-europe-norway-north | 1,682,700,109 | 2,434,134,698 | 717 | 627 | 16.01 | 7.32 |
| osea-europe-norway-north-3d | 471,765,524 | 661,057,937 | 1,323 | 1,125 | 6.33 | 1.23 |
| osea-europe-southeast | 1,441,951,180 | 2,084,087,332 | 515 | 759 | 19.52 | 15.36 |
| osea-europe-southeast-3d | 696,187,795 | 946,776,197 | 1,195 | 1,448 | 7.67 | 1.27 |
| osea-europe-southwest | 1,738,886,618 | 2,521,445,716 | 510 | 752 | 20.09 | 13.95 |
| osea-europe-southwest-3d | 286,693,384 | 384,804,760 | 494 | 344 | 3.41 | 0.51 |
| osea-europe-straits | 1,722,603,538 | 2,532,897,479 | 453 | 651 | 11.01 | 10.38 |
| osea-europe-straits-3d | 53,834,822 | 73,343,713 | 388 | 202 | 0.90 | 0.18 |
| osea-japan | 1,093,769,381 | 1,635,363,148 | 840 | 679 | 13.40 | 9.67 |
| osea-japan-3d | 484,276,371 | 657,506,065 | 694 | 585 | 5.90 | 0.86 |
| peru-raster | 0 | 0 | — | — | — | — |
| tides-currents | 1,737,101 | 7,958,517 | — | — | — | — |
| world-3d | 383,595,969 | 527,249,536 | 273 | 505 | 2.82 | 1.38 |
| world-shapes | 1,213,517,001 | 1,294,000,912 | 95 | 188 | 6.09 | 1.74 |

## Chart storage and routing time

Routing and depth sizes count the complete SQLite files in bytes. Routing seconds cover preparation only. The previous regional terrain packs carried separate chart depth data. In v5 the chart holds the depth references and supplies the original records to the renderer.

| Region | Prior routing | v5 routing | Reduction | v5 depths | Prior routing s | v5 routing s |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| noaa-east | 2,494,062,592 | 206,016,512 | 12.11× | 34,705,408 | 440.81 | 395.56 |
| noaa-gulf | 967,839,744 | 78,180,352 | 12.38× | 14,082,048 | 134.88 | 150.19 |
| noaa-lakes-rivers | 1,261,862,912 | 109,559,808 | 11.52× | 15,998,976 | 122.86 | 150.44 |
| noaa-north | 2,235,789,312 | 205,901,824 | 10.86× | 29,343,744 | 464.90 | 529.43 |
| noaa-pacific | 313,614,336 | 30,027,776 | 10.44× | 6,930,432 | 75.24 | 51.78 |
| noaa-west | 1,073,942,528 | 100,524,032 | 10.68× | 11,849,728 | 145.46 | 158.22 |
| osea-australia-east | 347,787,264 | 4,317,184 | 80.56× | 11,984,896 | 44.75 | 40.79 |
| osea-australia-other | 15,060,992 | 192,512 | 78.23× | 3,502,080 | 2.67 | 0.94 |
| osea-australia-west | 253,190,144 | 2,916,352 | 86.82× | 32,149,504 | 18.00 | 54.23 |
| osea-europe-britain | 911,577,088 | 86,220,800 | 10.57× | 28,819,456 | 87.71 | 113.11 |
| osea-europe-finland | 1,420,840,960 | 167,182,336 | 8.50× | 19,582,976 | 206.73 | 166.48 |
| osea-europe-north-sea | 946,700,288 | 347,668,480 | 2.72× | 7,122,944 | 264.42 | 440.65 |
| osea-europe-norway | 1,020,760,064 | 90,730,496 | 11.25× | 10,240,000 | 104.23 | 175.54 |
| osea-europe-norway-north | 1,167,990,784 | 67,600,384 | 17.28× | 11,624,448 | 194.07 | 149.52 |
| osea-europe-southeast | 753,516,544 | 9,097,216 | 82.83× | 10,940,416 | 46.80 | 66.64 |
| osea-europe-southwest | 750,796,800 | 43,909,120 | 17.10× | 12,898,304 | 72.87 | 129.22 |
| osea-europe-straits | 1,097,695,232 | 76,181,504 | 14.41× | 15,937,536 | 129.22 | 128.01 |
| osea-japan | 646,049,792 | 20,451,328 | 31.59× | 6,057,984 | 159.20 | 94.24 |
| Total | 17,679,077,376 | 1,646,678,016 | 10.74× | 283,770,880 | 2,714.81 | 2,994.97 |
