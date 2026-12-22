# Generating and releasing a pack

The C++20 generator uses GEOS to select intersecting vector sources, SQLite to check prepared inventories and up to four concurrent downloads for OSEA assets. The [generation workflow](../.github/workflows/build.yml) runs the Linux amd64 compiler identified by [generator.sha](../generator.sha). The planning job compiles the generation tool once, runs its tests and transfers the same SHA-256-checked executable to each build and publication job. In parallel a separate job compiles the pinned Chartplotter and support exporter once for all regions. Its checksum-verified bundle includes the existing GEBCO offline fixture, bootstrap database and notice in `share/bbn-chartplotter`, the same relative data location used by BBN's installed binaries. A missing asset or failed terrain smoke test stops the build before source acquisition. Each build handles one logical pack. PR jobs also acquire Brazil and Peru raster data directly and verify offline relocation and removal. No raster files enter the artifacts. The input to native installation is the same manifest and ordered sequence of volumes on every consumer. The [canonical definitions](../regions/catalog.json) contain all 31 selections. Only released and validated entries belong in the [public catalogue](https://github.com/bareboat-necessities/bbn-charts-packs/releases/download/catalog-v1/catalog.json).

The first attempt uses the official Debian Trixie image on Docker Hub. A GitHub Actions rerun uses the public ECR mirror if the first registry is unavailable or throttled. Use **Re-run failed jobs** to preserve successful jobs.

The compiler and native planning jobs run concurrently. CMake passes `-j "$(nproc)"` to the selected build system and CTest uses the same parallelism. An exact GitHub Actions cache hit for the pinned compiler commit and compiler recipe SHA-256 skips the second checkout, development packages and Chartplotter compilation. Both the archive digest and embedded generator pin must match. A missing or invalid cache triggers a fresh build. The cache contains build tools and bundled terrain fixtures only. All regional installation, verification and coverage checks still run. The regional matrix has no workflow concurrency cap. GitHub allocates runners according to the available account capacity. Each pull request uses the same native `jobs all` selection as a complete rebuild. The 14 terrain jobs and the full NOAA station export run alongside the vector, shapes and virtual packs. The small offline and live tests supplement those production attempts. Regional workers install runtime libraries and retrieve both binaries instead of installing the build toolchain. The generator fetches the NOAA active and polygon catalogues in parallel, selects up to 16 CPU workers for chart preparation and counts the four SQLite shards concurrently. It keeps the four-way Zstandard worker limit for normal compression. These settings affect generation resources only. Every reader uses the same files.

Once per nonempty matrix, the first build job also runs the offline terrain integration test. It checks a New York subset through zoom 12 and then generates the 13 regional masks through zoom 7 and worldwide terrain through zoom 9. It installs them together, moves the registry, verifies the files, decodes each region through the installed reader and compares every shared tile's compressed samples. The bundled GEBCO grid exercises the reader and overlap handling. Regional sources, mixed resolution seams and rendered normals still need separate checks.

### Terrain acquisition

The generator writes the exact acquisition windows to `terrain-windows.txt` in its scratch cache. The native exporter runs once per region, reuses the viewer's tile selection and subdivides capped windows before transferring any rasters. It deduplicates by provider, zoom, X and Y, then transfers in parallel across providers using the existing download memory budget. Parent requests and finer requests remain distinct. A failed required transfer fails the build.

Use `bbn-support-export CACHE terrain-plan WINDOWS` for an offline count of the windows, raw requests and unique provider tiles. Each line of WINDOWS contains west, south, east and north in decimal degrees separated by spaces. Split at the date line. The production `terrain-inputs` operation additionally downloads the plan. Neither operation changes the output tile mask.

### Full inventory and release status

The audit summary lists each of the 31 definitions, verification status, byte counts and release review status. A missing job, incomplete verification, inconsistent snapshot or reduced terrain zoom fails the full build. Run `native/bbn-pack publish inventory --folder reports` on downloaded reports to reproduce the summary. The command does not upload anything. Approval is a separate check against the exact revision and a missing approval always blocks the corresponding release. A green pull request cannot publish. Production publication runs from main with the publication option or on schedule.

## Manual builds

Use **Actions → Universal prepared packs → Run workflow**. Select an exact ID such as `osea-japan`, standalone `world-3d`, a region such as `region:japan` (including terrain), a collection such as `europe`, a provider such as `osea`, a type such as `terrain`, or `all`. Choose **rebuild** to ignore the prior input fingerprint. Publication defaults to off. The reusable workflow accepts the same inputs. The weekly clock is UTC.

| Day at 05:23 UTC | Cohort |
| --- | --- |
| Monday | NOAA and accompanying terrain, Peru and Brazil virtual manifests |
| Tuesday | OSEA Japan and terrain |
| Wednesday | World shapes, worldwide 3D and hydrography |
| Thursday | OSEA Europe and terrain |
| Friday | NOAA retry and changed inputs |
| Saturday | OSEA Australia and terrain |
| Sunday | Verify active manifests and uploaded digests, clean eligible managed releases |

Both NOAA catalogue hashes must remain unchanged through acquisition. Publication compares shared input snapshots across every pack, including terrain that draws depth data from a neighboring collection and the world shapes catalogue. Rebuild dependent terrain whenever one of those inputs changes. Incomplete upstream OSEA publication aborts the job. Rerun after upstream publication completes. The input digest includes the region definition, compiler commit, data identities, tooling and licence notices. Network terrain products and predictions also include the ISO week to refresh dynamic inputs. A matching active revision skips data download and preparation after source metadata checks. The current update unit is an entire logical pack.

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

The generator retries HTTP 404 on the two NOAA rolling catalogue URLs after 5, 10 and 20 seconds, opening a fresh connection each time. A persistent failure stops the job. An unavailable release asset or a missing chart never counts as complete. BBN downloads the consolidated NOAA archive. The complete active catalogue and the ISO polygon catalogue must agree. OSEA acquisition checks each selected physical asset and optional depth companion against the upstream byte count and SHA-256. Multiple bands can share a single downloaded asset. The original package and catalogue are retained. BBN's `--prepare-cached --prepare-cell-list FILE` compiles the requested logical identities from these assets. The selection file contains one ID per line. The compiler rejects missing and duplicate IDs.

The report includes coverage by source, collection and selected usage bands, shared references, cold and warm runs, wall time, peak RSS in KiB, filesystem block I/O and installation and verification timings. In the work tree, `expected.json` records the selected input identities and `prepared.json` records published generation fingerprints. The workflow saves both `prepared.json` and `installed.json` for vector jobs. Each region reports the SHA-256 of the sorted upstream identities, encoded as a compact JSON array. The builder requires every expected ID and publication manifest, checks the warm log for rebuilding, verifies generation stability and checks the installed inventory after native installation in a different directory. The build checks do not establish native Windows, Raspberry Pi, visual or offline rendering compatibility. A public revision additionally needs those reviews.

[GitHub release limits](https://docs.github.com/en/repositories/releasing-projects-on-github/about-releases) allow up to 1,000 assets per release, each below 2 GiB. No aggregate release-size or bandwidth ceiling is stated there. BBN reserves one asset for the manifest and limits each volume to 1,800 MiB. [Standard public Linux runners](https://docs.github.com/en/actions/reference/runners/github-hosted-runners) advertise 14 GB storage, with a [six-hour hosted job limit](https://docs.github.com/en/actions/reference/limits). The workflow prints disk use and limits each job to 350 minutes. Configure the repository variable `BBN_LARGE_X64_RUNNER` to a provisioned Linux amd64 label when the source, working cache and compressed data exceed runner capacity. Plan especially for GEBCO and overlapping vector sources in terrain jobs. A larger disk does not extend the hosted job limit. Missing inputs or exhausted resources must fail the build. Never trim coverage to hide a failure.

## Release controls and recovery

The main-branch publication job checks [reviews.json](../reviews.json) against the exact generator SHA. Each generator entry must include a `platform_reports` object mapping `linux-amd64`, `linux-arm64`, `windows-amd64`, `windows-arm64`, `pi4` and `pi5` to native evidence URLs. Check that each result used identical input hashes and operated offline without local regeneration. Under `source_requirements`, list the applicable `source_reviews` IDs for every pack. Each required decision must be approved for the documented scope and conditions. For a verified build copy the manifest's `sources` and, for terrain, `terrain_sources` verbatim to its entry in `packs`. Set `source_ids` to the reviewed requirements in order. Each approved pack ID must have a `review_url` covering [source rights](redistribution.md), attribution, geometry and runtime evidence and the matching `input_sha256` from its build report. These records point to evidence reviewed by maintainers. The uploader checks their presence and identity, not the contents of the linked reports. An empty review registry blocks publication. Unreviewed source changes produce a candidate report and fail publication until the evidence is updated.

The workflow uploads to a draft, compares each server-reported asset digest and size, then publishes a uniquely named release. Promotion checks the released manifests again, preserves unchanged catalogue entries, rejects incompatible source cohorts and verifies the pending catalogue asset. A stable GitHub asset cannot be replaced atomically. The prior asset moves to `previous.json` immediately before renaming the verified candidate. The publisher attempts to restore the old name if the second rename fails. If the process is interrupted between renames, restore `previous.json` to `catalog.json` through the Releases API before resuming. A failed matrix leaves the old catalogue in place. A valid release can exist before it appears in the catalogue.

Sunday checks examine only the latest 100 releases for cleanup. They retain the current and previous catalogue entries and ignore unrelated tags, unmarked releases and candidates under 14 days old. Cleanup never deletes tags. This is deliberately conservative and can retain additional older assets.

## Offline visual comparisons

The workflow runs the viewer under Xvfb using Mesa software Vulkan. Enable the same checks locally with `BBN_COMPARE=1` on a system with a working Vulkan display. Vector jobs capture each applicable location listed in [visual.cpp](../tools/visual.cpp) at 960 × 640 in day, dusk, night, rotated and tilted views. Both phases use one preparation worker for repeatable snapshot scheduling. This setting applies only to the visual check. The cold and warm preparation benchmarks use four workers. The local run requests four shades explicitly. The installed run uses the default. Each run is offline with relief and basemap disabled to isolate chart changes. Empty charts, logged chart mesh rebuilding or unequal PNG hashes fail the comparison.

`report/visual.json` records hashes and elapsed process times including initialization and PNG output. These are not interactive frame latencies. The local images and logs are under `report/screenshots`. Only the comparison JSON is uploaded to Actions while source-specific redistribution reviews remain open. These vector tests do not evaluate raster preparation, lighting or CDLOD seams.
