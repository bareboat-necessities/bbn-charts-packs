# Supporting packs

The Linux generator builds `chartplotter` and the headless `bbn-support-export` target from the same pinned checkout. Both use BBN's chart-data library. Run the normal generator so that input fingerprints, attribution, staging, verification and publication rules apply.

## World shapes

`world-shapes` uses `--install-basemap all`. Each level from Crude through Full needs its own BBN mesh database under `basemap/prepared`. The exporter checks the BBN application ID on each file. The viewer opens the available levels read-only, retains its local cache for overrides, and skips automatic downloads for installed levels.

## Terrain

All fifteen terrain selections inherit their parent coverage geometry. Web Mercator rows run north to south, with canonical eastward columns wrapping at the antimeridian. A one-tile halo surrounds the requested footprint at each zoom. Every ancestor down to the world root is included. The generator subdivides capped provider requests. It acquires the full worldwide grid and regional DEMs, then composes normalized heightfields with BBN’s shared terrain library.

The pack carries only the following terrain files.

- `normalized-terrain-v3/pack.sqlite3` stores terrain schema 3 samples, classifications, error metadata and source contributions. The tile generation key is `bbn-pack-v1` within this immutable revision.
- `normalized-terrain-v3/runs.txt` lists inclusive horizontal spans as four decimal integers per line in zoom, row, first column, last column order. The generator compares every database key to the expected spans. Workers use the index before opening a database, with at most two cached handles per worker.

The current export defaults to zoom 12. `BBN_TERRAIN_ZOOM` controls the level used for generation experiments. BBN still applies mutable chart surface information at display time and can sample other terrain for finer levels. The current exporter does not bake vector-derived depth adjustments into the heightfields. Full-scale coverage, seam comparisons, resource use, and higher-detail acceptance remain unverified.

## Tides and currents

`tides-currents` uses the [NOAA CO-OPS metadata API](https://api.tidesandcurrents.noaa.gov/mdapi/prod/) and [prediction API](https://api.tidesandcurrents.noaa.gov/api/prod/). The exporter requests 90 days by default. Set `BBN_HYDRO_DAYS` from 1 to 90 to evaluate shorter windows. Predictions are stored in the native hydro SQLite catalogue with relative, checksum-addressed sample files. Timestamps are Unix seconds in UTC, tide heights are metres above MLLW, and current vector components are metres per second.

The generation path requests ten-minute samples from reference stations. It requests regular currents in segments of at most 27 days plus the shared boundary date and removes the duplicate overlap. NOAA applies subordinate corrections. Subordinate products carry extrema and slack events only. An explicit provider statement that a station lacks predictions is stored in the `unavailable` table. Other missing prediction series or missing subordinate events block generation. Observations are excluded. Local products have precedence over packed products for the same station. Expired series cannot supply a present-time sample.

The 21 December 2026 metadata check returned 3,502 tide records and 4,448 current station/bin records. The latter include 279 entries marked W. NOAA explicitly reported predictions unavailable for ACT0261 bin 1. These are catalogue observations, not a count of successfully prepared predictions. Canadian and XTide data are excluded pending product-specific rights review. A full prediction run and component-level update measurements remain outstanding.
