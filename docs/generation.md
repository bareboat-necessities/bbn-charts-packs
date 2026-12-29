# Generating and releasing a pack

The C++20 generator uses GEOS to select intersecting vector sources, SQLite to check prepared inventories and up to four concurrent downloads for OSEA assets. The [generation workflow](../.github/workflows/build.yml) runs the Linux amd64 compiler identified by [generator.sha](../generator.sha). The planning job compiles the generation tool once, runs its tests and transfers the same SHA-256-checked executable to each build and publication job. For nonempty matrices it also compiles the pinned Chartplotter and support exporter once for all regions. Its checksum-verified bundle includes the existing GEBCO offline fixture, bootstrap database and notice in `share/bbn-chartplotter`, the same relative data location used by BBN's installed binaries. A missing asset or failed terrain smoke test stops the build before source acquisition. Each runner processes its assigned packs in separate scratch directories, up to four chart packs at a time. PR jobs also acquire Brazil and Peru raster data directly and verify offline relocation and removal. No raster files enter the artifacts. The input to native installation is the same manifest and ordered sequence of volumes on every consumer. The [canonical definitions](../regions/catalog.json) contain all 41 selections. Only released and validated entries belong in the [public catalogue](https://github.com/bareboat-necessities/bbn-charts-packs/releases/download/catalog-v5/catalog.json).

The first attempt uses the official Debian Trixie image on Docker Hub. A GitHub Actions rerun uses the public ECR mirror if the first registry is unavailable or throttled. Use **Re-run failed jobs** to preserve successful jobs.

CMake passes `-j "$(nproc)"` to the selected build system and CTest uses the same parallelism. An exact GitHub Actions cache hit for the pinned compiler commit and compiler recipe SHA-256 skips the second checkout, development packages and Chartplotter compilation. Both the archive digest and embedded generator pin must match. A missing or invalid cache triggers a fresh build. The cache contains build tools and bundled terrain fixtures only. All regional installation, verification and coverage checks still run. The build matrix uses at most three runners at a time, because every repository in the organization shares the same pool. A full selection uses nine jobs. Up to three groups hold the chart, raster, world and harmonic packs. Six groups hold regional terrain. The matrix lists the chart batches before regional terrain so long terrain transfers do not take every slot before the last chart batch starts. [Packs sharing a runner](#packs-sharing-a-runner) describes how the planner forms the groups. The small offline and live tests supplement those production attempts. Regional workers install runtime libraries and retrieve both binaries instead of installing the build toolchain. The generator fetches the NOAA active and polygon catalogues in parallel, selects up to 16 CPU workers for chart preparation and counts the four SQLite shards concurrently. It keeps the four-way Zstandard worker limit for normal compression. These settings affect generation resources only. Every reader uses the same files.

Once per nonempty matrix, one build job also runs the offline terrain integration test. The planner marks a batch other than the one with the slowest pack. It checks a New York subset through zoom 12 and then generates the 18 regional masks through zoom 7 and worldwide terrain through zoom 9. It installs them together, moves the registry, verifies the files, decodes each region through the installed reader and compares every shared tile's compressed samples. The bundled GEBCO grid exercises the reader and overlap handling. Regional sources, mixed resolution seams and rendered normals still need separate checks.

### Packs sharing a runner

Downloads, screenshots and verification leave most of a runner's four cores idle, so a chart batch runs up to four packs at once, longest first. Each later pack starts with a lower CPU priority, because the longest packs decide when the batch ends. [batches.cpp](../ci/batches.cpp) records the wall and CPU seconds of each pack. It requests another runner for every 20 minutes of CPU time, with a limit of three. `cpu.time` in each report holds the user and system time to check these numbers against. Regional terrain runs one pack at a time, because each pack already uses every core.

Regional terrain has its own runners. The longest region decides when the matrix ends, so [batches.cpp](../ci/batches.cpp) gives it a runner to itself and packs the others so that each batch should end within three quarters of that time. More runners would not finish any sooner. The times in the planner come from the complete runs of December 24 and 25, 2026, and assume that each region starts from its copy in the private relief cache.

[batch.sh](../ci/batch.sh) gives every pack its own scratch directory and X display and prints its log when it finishes. It waits for a running pack to end before starting the next one while less than 25 GiB is free. Set `BBN_PACK_LANES` and `BBN_PACK_FREE_GIB` to change either limit. Phase times in chart reports now include competition from other packs. Do not compare them with the sequential measurements in [benchmarks.md](benchmarks.md).

### Chart preparation memory in CI

Chartplotter picks a preparation budget that suits an onboard computer. On a runner that is 192 MiB, which admits about one OSEA chart at a time. Pack builds in CI start the generator through [chartplotter.sh](../ci/chartplotter.sh), which adds `--prepare-memory-mib 1024` to the preparation command, the most the generator accepts. Set `BBN_PREPARE_MIB` to try another value. Nothing changes for people who run Chartplotter or `bbn-pack` themselves.

The budget decides how many charts are prepared at once, not what they contain. On a four-core machine with the runners' GEOS version, preparing the charts of `osea-japan` took 170 seconds with 192 MiB and 65 seconds with 1024 MiB. Chart identities, coverage and screenshots were the same. Peak memory stayed near 290 MB, because Chartplotter reserves the worst case for each chart.

### Reusing verified pull request results

A pull request builds a pack only when something that affects it has changed. After each run the audit job saves the reports of every verified chart, world shapes and world terrain pack as `verified-packs-<key>`. The key covers `generator.sha`, the region definitions, licence notices, the build scripts, `build.yml` and every tool that the input fingerprint covers. The next pull request run with the same key downloads the other upstream catalogues again and compares their digests with the saved manifests. An exact match reuses the report. The audit then checks the complete chart union across reused and new reports.

Any difference means a normal build. That includes a new ISO week for world terrain, a result more than seven days old and an unavailable catalogue. The digests of the [stored NOAA release](#stored-noaa-release) take the place of the live ones, so pull requests build the NOAA packs again only after it is replaced. Raster and harmonic packs take seconds and always run. Edits to reviews, documentation, tests, `publish.cpp` or the batch planner do not change the key.

Only pull requests reuse results. Scheduled builds, manual builds and publication never read them. Results uploaded by forks are ignored. Use **Re-run all jobs** to rebuild every pack of a pull request from scratch.

To reissue one reviewed vector pack without refreshing its sources, set
`reissue_revision` on its entry under the pinned generator in `reviews.json`
to the exact public revision being replaced. On a publication push the
incremental build must first confirm identical inputs and that revision.
The new build repeats installation, verification and publication checks.
The request expires when the catalogue advances. Scheduled runs ignore it.
Regional terrain continues to require its exact reviewed manifest.
To rebuild a regional terrain archive with unchanged inputs, return that
entry to review by removing it from the active pin's approved packs. The
regional validation workflow forces a fresh generation for pending regions
on main. The existing catalogue stays active during validation. Check the
new draft's manifest, installed report and verification record before
restoring the approval with the exact staged manifest digest.

### Batch planning and retries

Run `native/bbn-pack jobs all | native/pack-batches` to inspect the exact matrix. Substitute any supported selection for `all`. Empty weekly selections skip generation. Each runner installs dependencies and downloads the shared executables once. The native generator still uses its own CPU and download parallelism. Each pack gets its own verification marker and measurements in `reports/report-<id>/` inside the batch artifact. Both audit and catalogue jobs merge these directories. A failed pack marks the job failed while allowing later packs to run. Rerunning a failed job repeats that batch. On release runs the publisher checks each changed pack and uploads it before cleanup. Catalogue promotion requires the selected jobs to succeed.

Generation shares a 330-minute clock per batch within the 350-minute job. This reserves time for setup, cleanup and report upload. Incomplete runs fail without a verification marker. The report includes `timeout.txt` for a deadline failure and, when available, `progress.tsv` with UTC Unix seconds, completed regional requests and planned requests. Counts include attempted transfers and cannot establish coverage. Compare `screenshots/local` and `screenshots/installed` with `visual.json` in chart reports. Provider responses and screenshot logs are excluded.

### Terrain acquisition

The exporter checks the SHA-256 of the downloaded native GEBCO 2026 file before reusing it. Large plans with at least 8,192 GEBCO requests can also stage a verified identifier grid if space permits. The original subset service remains available for fallback. Plans with at least 32,768 GEBCO requests are split over two to four processes, because GDAL reads and writes NetCDF under one lock per process. Copernicus requests that share a source file run together on 8 to 32 workers. Composition decodes each raster once and shares it between its workers.

Every vector build creates and verifies the compact routing database. It builds a spatial depth reference index from its own features, then compares cell IDs and fingerprints after installation. The Great Lakes check exercises the chart data off Chicago. Regional terrain jobs produce elevation tiles directly without a second vector build or a copy of the chart geometry.

The generator verifies the raw cache and the persisted source catalogue, then composes the pack database directly. This avoids building a second copy in the viewer’s prewarmed cache. The installed pack still goes through coverage checks and a full offline decode. Logs report acquisition, verification and composition times separately.

The generator writes the exact acquisition windows to `terrain-windows.txt` in its scratch cache. The native exporter runs once per region, reuses the viewer's tile selection and subdivides capped windows before transferring any rasters. It deduplicates by provider, zoom, X and Y, then transfers in parallel across providers using the existing download memory budget. Parent requests and finer requests remain distinct. A failed required transfer fails the build.

Use `bbn-support-export CACHE terrain-plan WINDOWS` for an offline count of the windows, raw requests and unique provider tiles. Each line of WINDOWS contains west, south, east and north in decimal degrees separated by spaces. Split at the date line. The production `terrain-inputs` operation additionally downloads the plan. Neither operation changes the output tile mask.

### Private relief cache

Most of a terrain build used to be spent downloading and cutting the same rasters again. Terrain jobs on `main` now keep them in the private container package `ghcr.io/bareboat-necessities/bbn-relief-sources`:

| Tag | Content | Stored by |
|---|---|---|
| `gebco-2026` | Both worldwide GEBCO 2026 grids | [seed-relief.yml](../.github/workflows/seed-relief.yml), after checking [gebco-2026.sha256](../ci/gebco-2026.sha256) |
| `<pack ID>-<revision>` | Rasters of one region | The terrain job, after verification |

Only fixed editions are stored: Copernicus 2021, GEBCO 2026 and the NOAA Coastal Relief Models of 2023 and 2025. Providers that update their data in place are always downloaded again. The revision is that of `src/relief` in the pinned Chartplotter, so a changed downloader starts a new copy. A build that finds rasters missing downloads them and stores the extended copy.

[relief-cache.sh](../ci/relief-cache.sh) uploads nothing but a short notice until GitHub reports the package as private, and asks again before every layer. Making the package public later would expose every copy in it, so delete its versions first. Each layer is checked against its SHA-256 on the way in. The generator then verifies every raster as if it had just been downloaded. A copy that is missing, damaged or too large for the disk only means that the build downloads from the providers. The two small worldwide overviews are not in this cache. They ship with Chartplotter, and [chartplotter.sh](../ci/chartplotter.sh) puts them in place for every terrain build. Pull requests and chart builds do not get access to it.

A new revision does not delete the previous copies. Remove old versions of the package by hand when they are no longer needed.

### Stored NOAA release

Each NOAA chart pack used to download the same 800 MB archive. NOAA's servers can also return lists and charts from different days, which stopped builds or combined new lists with older charts. Builds now share one verified release in the private container package `ghcr.io/bareboat-necessities/bbn-noaa-sources`:

| Tag | Content |
|---|---|
| `noaa-lists` | Both NOAA catalogues of the current release |
| `noaa-charts-<digest>` | All charts of the release with these catalogues, as split and indexed by the pinned Chartplotter |

The **Store the current NOAA release** job in [build.yml](../.github/workflows/build.yml) runs [noaa-files.sh](../ci/noaa-files.sh) on `main`. It replaces the release at the start of the scheduled Monday and Friday builds. It also runs when a build on `main` contains NOAA chart packs and no usable release is stored. For a manual replacement, choose **refresh_noaa** in the manual build together with a selection that contains NOAA chart packs. The job stores a release only if the edition and the latest update of every active chart match the catalogues. It deletes a release after ten days, when no build can use it anymore, and uses the same checks for a private package as the relief cache.

All jobs of a run take their catalogues from the plan. NOAA vector packs restore the matching charts. Chartplotter verifies each one offline. Other regions whose acquisition margins intersect NOAA coverage need only the catalogues. The agreement and coverage checks stay in place.

When the stored release is missing, more than eight days old or from another Chartplotter revision, the pull request planner obtains a single pair of NOAA lists. Each runner verifies its archive against that pair before preparing any NOAA chart. Pull requests from this repository can read the private package. Only main can update it. Forks use NOAA directly.

Even a change to an archive timestamp changes the list digest. After a new generator has stored its release on main, repeat the chart audit against those exact lists before recording the regional approvals. The workflow reuses unchanged pack receipts and rebuilds selections with changed inputs. The routing preparation step requests an 8192 MiB database budget for large regions such as NOAA East. Chartplotter's default remains 2048 MiB.

Published packs must all name the same NOAA release. A stored release stays the same between two scheduled builds, so packs reviewed on different days still fit together. In return, a pack can contain charts that are up to four days older than NOAA's current ones. The next scheduled build brings them up to date.

### Full inventory and release status

Build the tides-currents release in an empty scratch directory with `/absolute/path/to/native/harmonic-pack /absolute/path/to/chartplotter`. The CI wrapper selects this executable. Check the [edition and measurements](results/harmonics-967.md). The original forecast exporter is a diagnostic and its output cannot pass the release gate.

PR builds validate the full 18-region vector union, both virtual downloads, world shapes, world terrain, harmonic data and any additional IDs in the pinned review ledger. The release push rebuilds reviewed inputs with publication enabled. A change to generator.sha starts [regional validation](../.github/workflows/terrain.yml) independently. It uses a separate concurrency group so read-only trials do not hold the release queue. The workflow can also be dispatched manually. Approving reports alone skips those trials. When a change outside the weekly policy invalidates a reviewed regional terrain pack, remove the outdated entry from the active generator’s review list. The terrain workflow stages pending regions for fresh verification. Keep the current public entries until the complete replacement cohort passes review. Failures stay visible in Actions and cannot publish. Use the trial reports to check exact inputs before adding a reviewed ID. The next PR will include that ID in its required build matrix.

The forced all-pack rebuild audit summary lists each of the 41 definitions, verification status, byte counts and release review status. A missing job, incomplete verification, inconsistent snapshot or reduced terrain zoom fails the full build. Run `native/bbn-pack publish inventory --folder reports` on downloaded reports to reproduce the summary. The command does not upload anything. Approval is a separate check against the exact revision and a missing approval always blocks the corresponding release. A green pull request cannot publish. Production publication runs from main on schedule, on explicit publication requests, or after a main-branch change to reviews.json or generator.sha. The latter selects the pinned generator's reviewed IDs with `native/bbn-pack publish reviewed`. This is a planning list only. Every changed pack must pass a fresh build, installation, verification and exact input review before upload.

## Scheduled updates

The [daily workflow](../.github/workflows/build.yml) starts from this UTC schedule. It expands each selection to include all regions that share a rolling chart catalogue, including neighbouring 3D coverage. NOAA, Australia and Japan share Pacific coverage, so their jobs check one another’s inputs. An unchanged input reuses the active revision. Only Monday and Friday request a fresh NOAA release when a valid stored one exists.

| Day at 05:23 UTC | Cohort |
| --- | --- |
| Monday | NOAA with a new release and accompanying terrain, Peru and Brazil virtual manifests |
| Tuesday | OSEA Japan and terrain |
| Wednesday | World shapes, worldwide 3D and hydrography |
| Thursday | OSEA Europe and terrain |
| Friday | NOAA with a new release |
| Saturday | OSEA Australia and terrain |
| Sunday | Verify active manifests and uploaded digests, clean eligible managed releases |

### What can publish automatically

Only a scheduled run of the upstream repository on `main` can authorize routine changes. The [weekly publisher](../ci/weekly.hpp) uses the committed review for the pinned generator as its baseline. It reproduces the approved and candidate input digests from the recipe, region, notices and source records. These changes are eligible without another PR.

* NOAA can update both chart lists under the same provider URLs and agreement digests.
* OSEA can update chart bytes and generation IDs. The publisher downloads the immutable catalogue by its SHA-256 digest. It checks completion, the regional endpoint, format, attribution, profile, hydrography inventory and declared depth contributors against the [approved profiles](../ci/osea-profiles.json).
* Terrain can advance to the current ISO week and use the reviewed chart updates. Each new regional manifest requires a fresh native installation, full decode, matching installed inventory, reviewed terrain sources and unchanged zoom coverage.

The workflow stages private drafts after verification. Before publication it checks every planned report, validates retained revisions, compares prepared and installed chart identities and image hashes, and audits the complete vector union for each changed collection. It checks the exact manifests again, including the draft asset digests, then publishes the combined catalogue and reads it back. The Actions logs record the approved input and manifest digests. The workflow leaves the committed ledger and staged fixtures intact.

A missing report, failed validation or change outside this scope stops the scheduled update. Review new generator pins, source terms, providers, hydrography inventories, region definitions, basemap editions and harmonic editions separately. After reviewing an OSEA source change, run `native/bbn-pack publish weekly-profiles` with the updated ledger and review its output before replacing the profile file. Never derive a new trusted profile from an unreviewed update.

For a read-only rehearsal, collect one run’s build reports in `reports/report-<id>` and pass its planned JSON array of IDs on standard input to `native/bbn-pack publish weekly-check --folder reports`. This repeats candidate checks and the changed vector unions. If a transient lookup rebuilt a vector while peers stayed unchanged, put the public `catalog.json` in the reports directory for the rehearsal. The publisher retains the active revision only when generator, sources, input digest, chart count and inventory digest match. A real change requires a full collection audit. The live job loads the catalogue from GitHub, verifies its digest and checks retained revisions and remote release assets. Neither manual dispatch nor pull requests enable scheduled approval.

## Manual builds

Use **Actions → Universal prepared packs → Run workflow**. Select an exact ID such as `osea-japan`, standalone `world-3d`, a region such as `region:japan` (including terrain), a collection such as `europe`, a provider such as `osea`, a type such as `terrain`, or `all`. Choose **rebuild** to ignore the prior input fingerprint. Publication defaults to off. The reusable workflow accepts the same inputs. The weekly clock is UTC.

Both NOAA catalogue hashes must remain unchanged through acquisition. The reader preserves the actual `ENC_ROOT/USERAGREEMENT.TXT` when it splits the national archive. The generator compares its SHA-256 with the reviewed original and refuses missing or changed terms. It also records the separate normalized display-text digest and official terms URL. Release descriptions link to the [central release notices](release-notices.md), the official NOAA agreement and the full reviewed text. Review the exchange-set notices with the exact candidate before publication. Publication compares shared input snapshots across every pack, including terrain that draws depth data from a neighboring collection and the world shapes catalogue. Rebuild dependent terrain whenever one of those inputs changes. Incomplete upstream OSEA publication aborts the job. Rerun after upstream publication completes. The input digest includes the region definition, compiler commit, data identities, generation code, shared headers and licence notices. Publication, benchmark and standalone map/coverage CLI source files are excluded because they do not change generated data. The first run with this narrower fingerprint requires new input approvals. All publication checks still execute. Review NOAA inputs at the collection level using the two catalogue hashes and agreement digests. The inventory comparison still checks all chart identities and bands. Regional and world terrain include the ISO week in their input digests. A matching active revision skips data download and preparation after source metadata checks. The current update unit is an entire logical pack.

For a local rehearsal, use an isolated checkout of the pinned BBN tree at `plotter` on Linux amd64. Install the Debian dependencies listed in the workflow. With the working directory at the root of this repository, run the following.

```sh
test "$(git -C plotter rev-parse HEAD)" = "$(cat generator.sha)"
cmake -S plotter -B bin -G Ninja -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=OFF
cmake --build bin -j "$(nproc)" --target chartplotter bbn-support-export
cmake -S . -B native -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build native -j "$(nproc)"
ctest --test-dir native -j "$(nproc)" --output-on-failure
native/bbn-pack jobs region:japan
native/bbn-pack build --binary bin/chartplotter --id osea-japan --incremental
```

Keep a separate empty output directory for each attempt. Set `--output` and `--report` to change the defaults of `dist` and `report`. The isolated temporary cache is removed when the build exits. All public generation must run in GitHub Actions. Never publish a rehearsal build or a user's cache.

## Verification and resource requirements

For a pull request or a forced rebuild of all vectors, download the report artifacts into separate `reports/report-<id>` directories. Run `native/bbn-pack audit reports` to repeat the final workflow check. It compares prepared and installed fingerprints within each pack, deduplicates installed chart IDs by collection and checks the union against the complete upstream identity digest. The check also requires matching source snapshots, regional counts, band totals and shared reference counts. The workflow saves the result as `coverage-union.json`. Partial and incremental selections retain their per-region checks and the publication check across retained and replacement sources.

The generator retries HTTP 404 on the two NOAA rolling catalogue URLs after 5, 10 and 20 seconds, opening a fresh connection each time. A persistent failure stops the job. An unavailable release asset or a missing chart never counts as complete. BBN downloads the consolidated NOAA archive. The complete active catalogue and the ISO polygon catalogue must agree. NOAA's servers can return a copy of either file that is up to a day old, and keep a separate copy for each content encoding. When the two disagree, the generator asks for the other copies and uses a pair from one release. OSEA acquisition checks each selected physical asset and optional depth companion against the upstream byte count and SHA-256. Multiple bands can share a single downloaded asset. The original package and catalogue are retained. BBN's `--prepare-cached --prepare-cell-list FILE` compiles the requested logical identities from these assets. The selection file contains one ID per line. The compiler rejects missing and duplicate IDs.

Before promotion the publisher checks both Approach and Harbor in the installed inventory at reference waterfronts across Europe, Australia and Japan. It also checks that every B4 cell in each pack has its B5 partner and vice versa. Shared overview cells cannot satisfy these checks.

The report includes coverage by source, collection and selected usage bands, shared references, cold and warm runs, wall time, peak RSS in KiB, filesystem block I/O and installation and verification timings. In the work tree, `expected.json` records the selected input identities and `prepared.json` records published generation fingerprints. The workflow saves both `prepared.json` and `installed.json` for vector jobs. Each region reports the SHA-256 of the sorted upstream identities, encoded as a compact JSON array. The builder requires every expected ID and publication manifest, checks the warm log for rebuilding, verifies generation stability and checks the installed inventory after native installation in a different directory. The build checks do not establish native Windows, Raspberry Pi, visual or offline rendering compatibility. A public revision additionally needs those reviews.

[GitHub release limits](https://docs.github.com/en/repositories/releasing-projects-on-github/about-releases) allow up to 1,000 assets per release, each below 2 GiB. No aggregate release-size or bandwidth ceiling is stated there. BBN reserves one asset for the manifest and limits each volume to 1,800 MiB. [Standard public Linux runners](https://docs.github.com/en/actions/reference/runners/github-hosted-runners) advertise 14 GB storage, with a [six-hour hosted job limit](https://docs.github.com/en/actions/reference/limits). The workflow prints disk use and limits each job to 350 minutes. Configure the repository variable `BBN_LARGE_X64_RUNNER` to a provisioned Linux amd64 label when the source, working cache and compressed data exceed runner capacity. Plan especially for GEBCO and overlapping vector sources in terrain jobs. A larger disk does not extend the hosted job limit. Missing inputs or exhausted resources must fail the build. Never trim coverage to hide a failure.

## Release controls and recovery

Keep the batch runner's `verified.txt` with each newly generated manifest. Promotion requires exactly the pack ID and a newline in that file. For terrain, retain `installed.json` so the publisher can compare the installed tile index, per-zoom counts, maximum zoom and source inventory with the manifest. Keep `prepared.json` and `installed.json` beside each vector manifest in the promotion reports. Both the full inventory check and promotion compare these files and the reported chart count. All changed regions in the same collection must agree on the fingerprint of every shared chart. A matching chart ID alone would miss two different revisions. Retained regions still have to match the same upstream source snapshot.

The main-branch publication job checks [reviews.json](../reviews.json) against the exact generator SHA. Each generator entry must include a `platform_reports` object mapping `linux-amd64`, `linux-arm64`, `windows-amd64` and `windows-arm64` to four distinct Chartplotter native job URLs from the same reference workflow run. Record the artifact ZIP SHA-256 in `reference_sha256` and the SHA-256 of its `manifests.sha256` file in `reference_manifest_list_sha256`. Verify the tested merge tree matches the generator tree when a PR workflow uses a synthetic merge commit. The offline publisher checks the evidence structure. Review job conclusions and artifact contents before recording it. Physical Raspberry Pi 4 and 5 benchmarks are optional and cannot substitute for a missing reader result. Check that each result used identical input hashes and operated offline without local regeneration. Under `source_requirements`, list the applicable `source_reviews` IDs for every pack. Each required decision must be approved for the documented scope and conditions. For a verified build copy the manifest's `sources` and, for terrain, `terrain_sources` verbatim to its entry in `packs`. For world shapes also copy `basemap_sources` so all four edition fingerprints must match. Set `source_ids` to the reviewed requirements in order. Each approved pack ID must have a `review_url` covering [source rights](redistribution.md), attribution, geometry and runtime evidence and the matching `input_sha256` from its build report. These records point to evidence reviewed by maintainers. The uploader checks their presence and identity, not the contents of the linked reports. An empty review registry blocks publication. Run `native/bbn-pack publish check --folder dist` on a single pack to check the manifest without network access. A valid pack awaiting review returns 3. Review-ledger pushes record that result in held.txt and skip upload for that pack. An explicit publication request fails on an unapproved selection. Validation errors, failed uploads and incompatible combined snapshots block catalogue promotion. A held pack keeps its previous catalogue entry if one exists.

The upload step leaves each reviewed pack in a draft and checks every server-reported digest and size. Promotion rechecks each staged asset, validates the combined catalogue with retained entries and enforces the reader's catalogue size limit before publishing the drafts. Before publishing drafts it also checks the retained packs for expired forecasts, missing public manifests, changed volume digests and unexpected assets. It verifies each new public release again before rotating the catalogue. A failed promotion can be retried against already published assets with matching digests. A stable GitHub asset cannot be replaced atomically. The prior asset moves to `previous.json` immediately before renaming the verified candidate. The publisher attempts to restore the old name if the second rename fails. If the process is interrupted between renames, restore `previous.json` to `catalog.json` through the Releases API before resuming. A failed matrix leaves the old catalogue in place. A valid release can exist before it appears in the catalogue.

The [release cleanup](../.github/workflows/prune-releases.yml) runs daily at 19:41 UTC. It keeps the newest three releases of each pack and deletes older ones without a grace period. Drafts count the same as public releases, and the build time in the tag determines the order. Releases referenced in `catalog.json`, `previous.json` or a manifest under `docs/results/staged` are also kept, so a pack can have more than three releases. Commit the staged report before three newer drafts of that pack exist to protect the reviewed draft. Cleanup ignores version 1 releases, unrelated tags, releases with edited notes and packs no longer in the definitions. It stops before deletion if it cannot read either catalogue. Git tags remain.

Run the workflow manually to list what would be deleted. Clear **dry_run** to delete. `native/bbn-pack publish prune-preview` prints the same list locally and needs a GitHub token with write access to see drafts.

## Offline visual comparisons

The workflow runs the viewer under Xvfb using Mesa software Vulkan. Enable the same checks locally with `BBN_COMPARE=1` on a system with a working Vulkan display. Vector jobs capture each applicable location listed in [visual.cpp](../tools/visual.cpp) at 960 × 640 in day, dusk, night, rotated and tilted views. Both phases use one preparation worker for repeatable snapshot scheduling. This setting applies only to the visual check. The cold and warm preparation benchmarks use four workers. The local run requests four shades explicitly. The installed run uses the default. Each run is offline with relief and basemap disabled to isolate chart changes. Empty charts, logged chart mesh rebuilding or unequal PNG hashes fail the comparison.

`report/visual.json` records hashes and elapsed process times including initialization and PNG output. These are not interactive frame latencies. The local images and logs are under `report/screenshots`. Only the comparison JSON is uploaded to Actions while source-specific redistribution reviews remain open. These vector tests do not evaluate raster preparation, lighting or CDLOD seams.


For cleanup, the 14-day grace period starts at publication for public assets. Drafts must have both a build timestamp and last update at least 14 days old. Missing or invalid dates prevent removal. The current catalogue and previous validated revisions remain protected.

## Publishing regions

Edit the chart and matching relief definitions in `regions/catalog.json`.
Keep both polygons identical, map the region to a supported provider, add a
visual comparison and record the required sources.

The inventory assertions protect the agreed release scope. When adding a
new chart and terrain pair, update the definition and terrain counts in
`tests/test_coverage.cpp` and the installed terrain count in
`tests/terrain_e2e.cpp`. For example, one additional vector pair changes
41 definitions and 19 terrain selections to 43 and 20. Add representative
points for the new region and its boundaries, check the full source union
and verify identical masks for the pair. Run the native inventory and
terrain tests. Keep the 41 and 19 checks when only moving a boundary.

Publish all affected regions together when moving a boundary. Each manifest must match the current definition.

Preview the map with `native/region_map --preview < regions/catalog.json > preview.svg`.
The legend expands for additional regions in a collection. Regenerate
`regions/coverage.svg` with `native/region_map` before running CTest.
The definitions file plans
builds. Only the verified release manifests enter the version 5 catalogue at
`releases/download/catalog-v5/catalog.json`. Each manifest includes the ID,
region, collection, coverage, revision, volumes and checksums. The reader
derives release URLs from these fields and the fixed repository origin.

The CLI and graphical manager discover new NOAA and OSEA regions from this
catalogue. Keep a vector ID and its matching relief ID in the same provider
namespace, with the relief suffix `-3d`. The client validates reciprocal
references when both are present. The list of virtual operations remains
fixed in the application. The eight MiB catalogue budget and 1,024-entry
limit apply independently of how many regions are currently published.

### Harmonic coverage

The converter checks the archive and TCD digests before parsing, converts the reference records and corrections once, and checks all station links and counts before compression and after offline relocation. Refresh the source approval when the edition changes.

## Verify public distribution

After promotion the publisher reads the public catalogue back and compares the entire snapshot with the intended entries, including retained revisions. A retry that finds the intended snapshot already in place repeats this check. The publisher checks each public manifest and GitHub asset digest and prints the number of verified entries against the total in the definitions. This permits a staged rollout while keeping incomplete coverage visible. A failed readback fails the job. Inspect the public URLs and rerun verification before retrying publication, since the release may already be visible.

Both virtual manifests must declare the matching built-in operation, forbid redistribution, have empty components, zero installed files and bytes, and carry the SHA-256 digest of empty content. The release contains only the manifest.

Run `native/bbn-pack publish verify-public` with GitHub CLI read access. It fetches the public catalogue and manifests over unauthenticated HTTPS, compares every item to the local definitions and checks GitHub's uploaded asset states, canonical URLs, byte sizes and SHA-256 digests. It requires one instruction manifest and no volumes for each virtual raster operation. It checks that the catalogue digest still matches at the end. A partial rollout prints the verified entries as JSON lines and exits unsuccessfully with missing IDs. Drafts and prereleases fail.

Use `native/bbn-pack publish verify-bytes` to independently download and hash every public volume too. Budget for the entire collection's network traffic and one volume of temporary space. Neither command writes to GitHub.

### Measuring compact packs

The full chart audit writes a per-region table to the Actions summary.
Run `bash ci/storage-report.sh reports` against the extracted build reports
to reproduce it. The comparison uses installed file sizes recorded by the
writer after checkpointing. The 18-region baseline is 17,679,077,376 bytes
of routing data. Compare the same inputs when interpreting a size change.
The routing column times the offline preparation command separately from
verification. Adding those times across parallel runners measures aggregate
work and may exceed the duration of the workflow.
