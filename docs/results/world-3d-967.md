# World relief trial with build 967

On 22 December 2026 the [native generator](https://github.com/bareboat-necessities/bbn-charts-packs/commit/aba79590f17541aa9cd7de78c600c1ed74352b79) used [Chartplotter build 967](reader-967.md) and its matching support exporter on Linux amd64. This local disk-backed trial measured the actual global pyramid. It provides no regional relief, public release or Raspberry Pi performance evidence.

## Grid and redistribution review

The [GEBCO 2026 ice surface elevation file](https://dap.ceda.ac.uk/thredds/fileServer/bodc/gebco/global/gebco_2026/ice_surface_elevation/netcdf/GEBCO_2026.nc) measured 7,466,018,396 bytes. Its SHA-256 was `71ceeb56a4b917a3f2d9fe3c6da8e7c5c5e6d8185b373eca6bac9a4d61cb3223`. The local HTTP validator matched the origin ETag `69e8d8d5-1bd02665c` and timestamp 22 April 2026 14:19:01 UTC. The two lower-resolution grid downloads measured 1,843,780 and 29,229,880 bytes. The [evidence file](world-3d-967.json) includes their hashes and the installed index, manifest and volume hashes.

The [GEBCO terms](https://www.gebco.net/data-products/gridded-bathymetry/terms-of-use) permit distribution and adaptation of the published grid with acknowledgement. This review covers only GEBCO 2026 resampled for world relief, excluding underlying surveys and regional sources. Preserve the [grid citation](https://www.gebco.net/data-products-gridded-bathymetry-data/gebco2026-grid), method, datum and model warnings in the [credits](../../LICENSES/credits.md) and [terrain notes](../../LICENSES/TERRAIN.md). GEBCO, IHO and IOC do not endorse this unofficial derivative. Do not use it for navigation or safety at sea.

## Installed checks

All four source notice hashes matched. The world-shapes and terrain masks matched. The maximum zoom levels were Low 3, Medium 5, High 7 and Full 9. The generator removed the source cache before compression. Two checksum passes verified one 609,300,224-byte volume for 956,672,163 installed bytes. The reader decoded all 349,525 installed tiles from zoom 0 through 9 offline. The installed index matched every expected count and reported only GEBCO 2026 at approximate mean sea level.

| Phase | Seconds | Peak KiB |
| --- | ---: | ---: |
| Compression | 9.97 | 101,768 |
| Installation | 4.18 | 39,872 |
| Verification | 2.02 | 34,984 |
| Installed tile decoding | 12.00 | 25,656 |

The trial took 608 seconds from first download setup to the end of the first volume checksum pass. Compression uses the writer's process peak. Each other row measures its own child. The publisher accepted the complete installation record in a local inventory test. Independent negative tests changed the zoom 9 count, substituted a different source, and removed the completion marker. Each test blocked the affected entry.
