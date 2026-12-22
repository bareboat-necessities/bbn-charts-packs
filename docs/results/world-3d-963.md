# Worldwide relief with the full GEBCO grid, build 963

On December 22, 2026 the local Linux amd64 [native pack writer](https://github.com/bareboat-necessities/bbn-charts-packs/commit/a5b8c03f5a1c55db189ad07e632f2fbeeedb9af4), [Debian reader](reader-963.md) and [source-checked exporter](terrain-fixtures-963.md) completed the full world relief trial. This is a local measurement using disk-backed storage. The pilot volume has no public release URL.

## Inputs and rights

The [native ice-surface elevation grid](https://dap.ceda.ac.uk/thredds/fileServer/bodc/gebco/global/gebco_2026/ice_surface_elevation/netcdf/GEBCO_2026.nc) measured 7,466,018,396 bytes. The server reported 22 April 2026 at 14:19:01 UTC and ETag `69e8d8d5-1bd02665c`. The downloaded file hashed to `71ceeb56a4b917a3f2d9fe3c6da8e7c5c5e6d8185b373eca6bac9a4d61cb3223`. Chartplotter verified the native grid before use. The installed terrain database identified only GEBCO 2026, at approximate mean sea level.

The [GEBCO terms](https://www.gebco.net/data-products/gridded-bathymetry/terms-of-use) permit adaptation and redistribution of the published grid. Preserve the [2026 citation and model limitations](https://www.gebco.net/data-products-gridded-bathymetry-data/gebco2026-grid), resampling disclosure, mixed datum caution and the endorsement and safety exclusions in the [credits](../../LICENSES/credits.md) and [terrain notices](../../LICENSES/TERRAIN.md). This unofficial relief is unsuitable for navigation or safety at sea. This review applies only to the identified world grid and excludes the regional datasets.

## Results

The [manifest and digest records](world-3d-963.json) cover one 609,293,064-byte volume and 956,696,739 installed bytes. Two separate checksum passes matched the volume to the manifest. The Low, Medium, High and Full limits were zoom 3, 5, 7 and 9. The world-shapes mask matched the relief mask. All 349,525 tiles were present from zoom 0 through 9. The native reader reopened the installed index, confirmed its source and coverage fields and decoded every tile offline after the build had removed the raw grids. All four source notice hashes matched.

| Measurement | Seconds | Peak KiB |
| --- | ---: | ---: |
| Compression | 8.36 | 101,672 |
| Offline installation | 3.41 | 39,904 |
| Offline verification | 1.86 | 34,856 |
| Installed tile decoding | 13.94 | 25,532 |

The full trial took 709 seconds including network retrieval, grid validation, export, packaging, installation, verification, decoding and a separate checksum pass. Compression reports the writer process peak. The other three measurements isolate the respective child process. Concurrent pilots shared the disk.
