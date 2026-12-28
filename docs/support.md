# Supporting packs

The Linux generator builds `chartplotter` and the headless `bbn-support-export` target from the same pinned checkout. Both use BBN's chart-data library. Run the normal generator so that input fingerprints, attribution, staging, verification and publication rules apply.

## World shapes

`world-shapes` uses `--install-basemap all`. Each level from Low through Full needs its own BBN mesh database under `basemap/prepared`. The exporter checks the BBN application ID on each file. The viewer opens the available levels read-only, retains its local cache for overrides, and skips automatic downloads for installed levels.

## Terrain

Eighteen terrain selections inherit vector coverage. `world-3d` shares the worldwide shapes extent. It uses the full world relief acquisition path without fetching regional rasters, chart archives or shoreline polygons. The four level caps for Low, Medium, High and Full are zooms 3, 5, 7 and 9. All 349,525 tiles from zoom 0 through 9 are required. The shared parents keep the hierarchy continuous. Web Mercator rows run north to south, with canonical eastward columns wrapping at the antimeridian. A one-tile halo surrounds the requested footprint at each zoom. Every ancestor down to the world root is included. The generator subdivides capped provider requests. It acquires the full worldwide grid and regional DEMs, then composes normalized heightfields with BBN’s shared terrain library.

A Linux amd64 offline test used the bundled GEBCO grid to export all 349,525 world tiles in 24.68 seconds. Verification and compression took 4.59 seconds. The 18 test volumes totalled 586,546,479 bytes and installed to 910,171,768 bytes. The viewer reopened the relocated pack alongside 13 regional fixtures through zoom 7. All 11,788 shared tile references matched. The test used memory-backed storage and the same input grid for all regions. Production source quality, release size, mixed-source seams and Raspberry Pi timing remain unverified.

The pack carries only the following terrain files.

- `normalized-terrain-v3/pack.sqlite3` stores terrain schema 3 samples, classifications, error metadata and source contributions. The tile generation key is `bbn-pack-v1` within this immutable revision.
- Regional packs include `normalized-terrain-v3/depths.sqlite`. Its spatial index holds the companion charts’ soundings, contours, depth ranges, coverage and barriers. The renderer samples these separately at close zoom.
- `normalized-terrain-v3/runs.txt` lists inclusive horizontal spans as four decimal integers per line in zoom, row, first column, last column order. The generator compares every database key to the expected spans. Workers use the index before opening a database, with at most two cached handles per worker.

The default regional zoom-12 and global zoom-9 masks contain 30,449 merged ranges covering 8,014,042 tile references across 18 regional packs and the world base, including shared tiles and halos. The generator verifies every child interval against its parent row before requesting elevation data and again when validating the database. These counts describe planned coverage. They do not establish that any source has been downloaded or that adjacent heightfields agree.

The regional export defaults to zoom 12. `BBN_TERRAIN_ZOOM` controls the level used for generation experiments. BBN still applies mutable chart surface information at display time and can sample other terrain for finer levels. This preserves chart observations closer together than the zoom-12 grid. Where a chart identifies its Great Lakes low-water plane, the reader subtracts depth from that elevation. Missing or ambiguous references leave the underlying elevation unchanged. The result is approximate and unsuitable for navigation.

## Tides and currents

The [harmonic pack](results/harmonics-967.md) contains annual nodal factors, equilibrium angles, constituent speeds, phase and amplitude, datum offsets, reference links, flood and ebb bearings and separate subordinate level, time and slack offsets. The client selects nearby records with SQLite R-tree queries. Distances and displayed civil times are computed in the client. No libtcd installation is needed on the reader. The data have no rolling forecast expiry.

## Earlier prediction experiments

The following measurements and provider notes apply to the retired prediction pipeline. They describe the inputs used in experiments and do not describe the published harmonic database.

### Canadian IWLS predictions

**This product is not to be used for navigation.** Bareboat Necessities provides this derivative for free, non-commercial evaluation. Read the [full CHS notice](CHS-NOTICE.txt) and [distribution conditions](redistribution.md#canadian-water-levels).

Install `tides-currents` once. Start `chartplotter --offline --hydro-provider canada` and enable the tides layer to inspect Canadian values. The viewer identifies CHS and uses UTC. Canadian values are in metres relative to the station datum. Never add them to soundings or assume equivalence with NOAA MLLW. The viewer excludes this layer from own-boat station requests and navigation contexts.

The compiler snapshots the [IWLS station catalogue](https://api-iwls.dfo-mpo.gc.ca/api/v1/stations?time-series-code=wlp) and selects only CHS-SHC wlp series. The generator requests up to 30 days per segment at five-minute resolution. It checks timestamps, station and series identities, flags, overlap values and continuity before retaining every second five-minute sample. Some sites such as Povungnituk (04550) return native 15-minute samples even for a five-minute request. Preserve each such sample and verify the entire series on its own grid. Changing cadence or missing rows fails the build. The manifest counts these files in `iwls_15_minute_files`. The accepted prediction metadata is quality code 2 and reviewed false. Unknown quality, partial windows or missing stations stop the build. A station explicitly marked inactive can still have predictions. With [the exporter update](https://github.com/bareboat-necessities/bbn-chartplotter/pull/235), an inactive station remains searchable even when CHS returns empty arrays for every window and both halves of every window. The exporter records a reason instead of creating a series. A timeout or an empty window at an active station fails the build. The audit checks identities and inactive status against the pinned inventory before packaging and after relocation. The manifest reports the number of unavailable Canadian forecasts in `iwls_unavailable`. The pack contains neither raw IWLS feeds nor live observations. Canadian stations use product 2 in the existing spatial database and the canada directory for checksummed series.

The December 22 Linux amd64 pilot found 1,088 eligible stations in 1,149 records. Six live 30-day segments for Halifax and Tasiujaq yielded 12,961 ten-minute samples per station. A Canadian-only fixture occupied 115,885 bytes compressed and 456,353 bytes installed. It passed offline installation and verification after relocation. These figures exclude NOAA and other Canadian stations. The initial test used curl with the workspace trust bundle. With the same trusted CA selected for libcurl at link time, the native exporter fetched both 90-day series in 6.83 seconds. Its Canadian sample files matched the initial run byte for byte. Certificate verification remained enabled.

### Earlier forecast builds

`tides-currents` uses the [NOAA CO-OPS metadata API](https://api.tidesandcurrents.noaa.gov/mdapi/prod/) and [prediction API](https://api.tidesandcurrents.noaa.gov/api/prod/). The exporter requests 90 days by default. Set `BBN_HYDRO_DAYS` from 1 to 90 to evaluate shorter windows. Predictions are stored in the native hydro SQLite catalogue with relative, checksum-addressed sample files. Timestamps are Unix seconds in UTC, tide heights are metres above MLLW, and current vector components are metres per second.

The generation path requests ten-minute samples from reference stations. It requests regular currents in segments of at most 27 days plus the shared boundary date and removes the duplicate overlap. NOAA applies subordinate corrections. Subordinate products carry extrema and slack events only. The exporter records explicit provider denials in the `unavailable` table. For subordinate events it first retries a failed full request in non-overlapping UTC intervals of up to 27 days split at New Year. It records an unavailable product only when NOAA returns its recognized no-product message for both the full window and every interval. The station remains indexed and contributes no forecast. The verifier rejects unknown reasons, contradictory products or complete loss of either tide or current coverage. See the [Malakal Harbor response](https://github.com/bareboat-necessities/bbn-chartplotter/actions/runs/50976308346/job/157373506089). Other missing prediction series or missing subordinate events block generation. Observations are excluded. Local products have precedence over packed products for the same station. Expired series cannot supply a present-time sample.

The generator verifies station links, both endpoints of the spatial index bounds and each product checksum before packaging and again after installation. It uses Debian's `libxxhash0` to match the existing BBN XXH64 file keys. The manifest and archive use SHA-256. Verification reads one product at a time with a 2 MiB series limit and a 256 KiB event limit. It rejects orphaned records, observations, regular series with gaps in the recorded time range and mismatches in the installed validity window.

The [live regression check](https://github.com/bareboat-necessities/bbn-chartplotter/actions/runs/50976836090/job/157375261136) retrieved 345 events at control station 1610367. NOAA reported no MLLW extrema for station 1841275 throughout the 90-day request. This is specific to that product and window.

The 21 December 2026 metadata check returned 3,502 tide records and 4,448 current station/bin records. The latter include 279 entries marked W. NOAA explicitly reported predictions unavailable for ACT0261 bin 1. These are catalogue observations, not a count of successfully prepared predictions. Canadian and XTide data are excluded pending product-specific rights review. A full prediction run and component-level update measurements remain outstanding.

## Local Linux amd64 measurements

In the earlier regional layout the C++ quadtree constructed all 15 terrain indexes through zoom 12 in 0.253 s on the development machine. The earlier Python implementation took 2.444 s, including interpreter startup. Concatenating indexes in catalogue order produced the same 29,515 spans and 9,678,258 tile references. SHA-256 was `4c18ac71dfc8e49d005189c87eb74799efd03af4c7534a2079e81dd81c3c489d` for both outputs. Counts include halos and overlap between packs.

A separate native exporter test used the bundled GEBCO grid and all 1,365 world tiles at zooms 0 through 5. The Linux amd64 build used GCC 14 at -O1, eight workers, fresh output directories on tmpfs and no network. The three runs include process startup. They exclude chart and regional source acquisition.

| Export path | Elapsed times (s) | Median (s) | Pack SQLite bytes | Additional world SQLite bytes |
| --- | --- | --- | --- | --- |
| Serial with intermediate cache | 1.677, 1.447, 1.370 | 1.447 | 5,414,912 | 5,623,808 |
| Concurrent sampling and ordered publication | 0.566, 0.456, 0.427 | 0.456 | 5,414,912 | 0 |

The comparison checked every tile's key, error, provenance, resolution, uncertainty and compressed samples. All six outputs matched on these fields. The exporter writes batches of 16 directly to the destination and limits pending terrain work to 16 plus twice the worker count. These results describe coarse-grid export only. Full provider-backed generation and Raspberry Pi installation require separate measurements.

The network-free `terrain_e2e` test takes the paths to `chartplotter` and `bbn-support-export`. It exports a New York subset, tests rejected updates and verifies regional and world terrain together after Unicode relocation.

An earlier Peru fixture also reopened every installed tile through BBN’s read-only terrain path. It decoded all 2,454 tiles with nonempty provenance in 0.109 s, using no local normalization. Generation applies the same `check-terrain` command after installation. The hydro tests also verify that offline lookups against an installed station pack leave the ordinary hydro cache directory absent on a fresh machine.

### Incomplete NOAA responses

The [earlier full run](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/50983450114/job/157397872480) stopped on a missing predictions field. Its final log also listed an unavailable subordinate forecast. The log did not identify the station behind the fatal error. The exporter retries invalid or truncated sample windows in disjoint inclusive ranges of up to seven days, split at calendar year boundaries. It checks ten-minute continuity and rejects missing segments. If a retry fails, its diagnostic includes the station, current bin and affected dates.

On December 22 the updated six-station pilot completed locally on Linux amd64 in 17.21 seconds for acquisition and preparation. Installation took 0.114 seconds and relocation, cleanup and verification took 0.113 seconds. The payload was 220,807 compressed and 900,905 installed bytes. This run used the workspace trust bundle and memory-backed storage. A fixture supplied the malformed response to exercise the retry path. The live pilot does not establish complete station coverage.

### Live NOAA and IWLS forecast pilot

Run `native/hydro_e2e "$PWD/bin/chartplotter" "$PWD/bin/bbn-support-export"` from the repository root with the pinned Linux tools. Pull requests run it once in the world shapes job. This is a separate temporary installation. The test selects tide stations 1612340 and 1610367 and current stations ACT1616 and ACT0091 at bin 1 from the live catalogues. It also selects CHS water-level stations 00490 and 04315. It requires both NOAA reference and subordinate products for 90 days. It verifies samples, splits the archive, removes the source, installs offline, relocates to a Unicode path and checks the Canadian series and notice and queries the four NOAA stations through Chartplotter with an empty writable cache.

On December 22 the combined six-station pilot ran on Linux amd64 using the workspace CA bundle. It downloaded and prepared 90 days in 19.58 seconds. The test deliberately split 220,807 compressed bytes into 27 small volumes to exercise multipart installation. Offline installation wrote a 900,905-byte payload in 0.104 seconds. Relocation, cleanup and verification took 0.092 seconds. Child peak RSS was 48,464 KiB. These are local workspace measurements on memory-backed storage. They cover neither the complete catalogues nor physical Raspberry Pi performance.

The job saves measurements in `report/hydro.time`. The child memory figure is the largest child peak across phases. The job discards the forecast files and volumes. The six-station result cannot establish worldwide coverage, redistribution permission or physical Raspberry Pi performance. The cross-platform reader fixture uses synthetic forecasts for reproducibility.

Before deciding whether to rebuild, the generator hashes both NOAA station catalogues and the IWLS inventory and records the configured forecast length and UTC refresh week. The exporter reads those exact downloaded catalogues. A changed inventory or prediction window invalidates the previous build, and an expired revision cannot be skipped as unchanged.

Production manifests record the common regular sample interval as `valid_from` and `expires` in UTC Unix seconds. Publication rejects sample data, incomplete windows, future start times and expired forecasts at upload and promotion. The availability of subordinate events is checked separately because their times vary by station.

## Confirming NOAA product availability

The December 22 90-day trial retained Malakal Harbor (1841275) as a subordinate station without high/low events. Eugene Island (8764311) is a reference station. It returned an explicit MLLW denial both for regular samples and for high/low events. The [exporter](https://github.com/bareboat-necessities/bbn-chartplotter/pull/235) checks the whole range and disjoint shorter requests for both products before recording that status. The paired pack validator requires the reference-station reason and rejects a subordinate-only reason on a reference station. A usable event response without samples or a partially populated series fails the build. No datum or station substitution is permitted.

A resumed hydro-only Linux amd64 diagnostic retained the two station identities and processed nearby 8764314 separately with 13,104 ten-minute samples and 284 high/low events across inclusive calendar days. This result covers the specific cases, not the entire 90-day inventory.

Christmas Bay (8772132) supplied 298 events for December 21 through March 22. Four adjacent pairs were out of UTC order. Sorting the complete event records retained every original timestamp, type and level. Duplicate event types at a timestamp still fail validation. NOAA station TEC4769 returned low water at 0.137 m and high water at 0.320 m in the same UTC minute on 2027-02-22. The [updated reader](https://github.com/bareboat-necessities/bbn-chartplotter/commit/aecb62013c3bb44515fb0316d9e6312a0ac564b0) preserves one of each type at the reported time only for subordinate tide predictions. A replay retained all 210 events with the original minutes, types and heights.

The resumed NOAA diagnostic reached all 3,502 tide stations. It stored 16,484,832 regular samples at 1,258 reference stations and 3,496 event products. Three stations had provider-confirmed denials, including Malakal Harbor, Eugene Island and 9450623. Three references had regular samples without an event file. Every station had a product or an explicit reason. This is a checkpoint before current predictions finish. See the separate [90-day Canadian test](results/iwls-90.md).

A subsequent ACT1466 bin 1 response included slack water and an ebb maximum at the same minute (2027-01-17 23:30 UTC). The [current event test](https://github.com/bareboat-necessities/bbn-chartplotter/commit/e178f51c0ef6cecf151d4d6e37a302008a7511cc) covers that case. A local replay of the 90-day response (SHA-256 `ba085f8dce89da50ff6def9dda8e9fde0f94b85534c9b263032b6e30772c4a97`) retained all 711 UTC times, event types and velocities after conversion to metres per second. Only a slack and a maximum can share a minute for subordinate currents. Two competing maxima, repeated types or three events at the same minute fail validation.

For BOS1104, NOAA reports weak and variable currents in bin 1 as text in place of both numeric sample and maximum/slack arrays. The [reader correction](https://github.com/bareboat-necessities/bbn-chartplotter/commit/454b01e536aefbdb38d4b09fb070f709bac06c19) recognizes this specific response shape. Unknown text remains a failure. The exporter tests every date range and probes the event product before marking a reference bin unavailable. A mixture of usable and denied sample windows fails the export. If samples are absent but events are available, it also fails instead of discarding data. The local 90-day diagnostic preserved all three bins. Bins 5 and 8 each retained 13,104 samples, while bin 1 retained the unavailability reason and no artificial zeros.
