# BBN prepared chart packs

This repository builds portable caches for [BBN Chartplotter](https://github.com/bareboat-necessities/bbn-chartplotter). A Linux amd64 worker generates one set of volumes per revision. Linux, Windows, Raspberry Pi 4 and Raspberry Pi 5 all receive those exact bytes. No CPU, OS, driver or GPU selector exists in the catalogue.

**Development status.** The [41 definitions](regions/catalog.json) describe the target inventory. Only validated revisions may appear in the [release catalogue](https://github.com/bareboat-necessities/bbn-charts-packs/releases/download/catalog-v2/catalog.json). Until the first promotion that URL can return 404. Check [Releases](https://github.com/bareboat-necessities/bbn-charts-packs/releases) for actual availability. No release sizes or hardware acceptance results are implied by the definitions.

**This product is not to be used for navigation.** Use official charts and publications for navigation. Check chart dates, survey quality, datum, prediction validity and each source's restrictions. OSEA is a community product. The EMODnet layer is for visual context and should never be used for navigation or safety at sea.

**Tides and currents** use the [free 20251228 XTide data](docs/results/harmonics-967.md) derived from NOAA stations. Use a Chartplotter build containing [the harmonic reader](https://github.com/bareboat-necessities/bbn-chartplotter/pull/240). It calculates nearby tides and currents offline. Subordinate stations supply corrected events only. The pack does not include Canadian IWLS predictions. For evaluation only. Do not use for navigation.

| Collection | Chart selections | Terrain selections | Global |
| --- | ---: | ---: | ---: |
| NOAA ENC | 6 | 6 | |
| OSEA Europe including Africa and Middle East | 8 | 8 | |
| OSEA Australia | 3 | 3 | |
| OSEA Japan | 1 | 1 | |
| Brazil and Peru direct provider acquisition | 2 | — | |
| World shapes, worldwide 3D and tides/currents | | 1 | 2 |

The [map and assignment report](regions/README.md) describe coverage and shared boundaries. Vector terrain inherits the chart mask. `world-3d` supplies independent global relief in the same four scale bands as `world-shapes` from Low through Full. Each regional selection can span multiple 1,800 MiB volumes. Brazil and Peru have declarative manifests and no redistributable chart payload here.

## Using the catalogue

With a compatible release of BBN, run the following commands. Download only after checking available space.

```sh
chartplotter --list-packs
chartplotter --download-pack-region japan --with-3d --with-shapes --with-tides-currents --dry-run
chartplotter --download-pack-region japan --with-3d --with-shapes --with-tides-currents
chartplotter --verify-packs
chartplotter --offline
```

**Version 2.** Packs now contain the v7 community charts. Chartplotter reads version 2 only and ignores installed version 1 packs until you update them. The version 1 releases stay available for older Chartplotter builds, but get no further updates.

```sh
chartplotter --update-packs
```

**Scotland.** Scotland north of 57.5 degrees north, with Orkney, Lewis, Harris and the Moray Firth, moves from `osea-europe-britain` to `osea-europe-norway`. An installed Britain pack keeps its area until you update it. Download the Norway pack before you update. The 3D packs follow in a later update. Until then `osea-europe-britain-3d` covers all of Scotland, so keep it installed.

```sh
chartplotter --download-pack osea-europe-norway --with-3d
```

Three European selections gave their northern strips to the two Norway selections. If you used a version 1 pack from before December 24, 2026, also download the pack that now covers your waters:

* Shetland, Fair Isle and the Faroes are in `osea-europe-norway`.
* Northern Norway, Iceland and East Greenland north of 65 degrees north, and eastern Finnmark, Murmansk and the Barents and Kara Seas north of 68 degrees north, are in `osea-europe-norway-north`.

For a USB installation keep the manifest and every volume together. A fresh profile also needs the verified IHO portrayal catalogue for vector packs. See the [reader guide](https://github.com/bareboat-necessities/bbn-chartplotter/blob/main/docs/packs.md).

## Building and reviewing

- [Generator, weekly schedule, validation and rollback](docs/generation.md)
- [Portable format and installation](docs/format.md)
- [Terrain, shapes and harmonics](docs/support.md)
- [Release notices and source credits](docs/release-notices.md), including [source rights and restrictions](docs/redistribution.md)
- [Benchmark measurements and limitations](docs/benchmarks.md)

Build the C++20 tools on Debian Trixie amd64 with the following commands.

```sh
sudo apt install jq build-essential cmake ninja-build pkg-config libcurl4-openssl-dev libssl-dev libgeos-dev libxml2-dev libsqlite3-dev nlohmann-json3-dev libxxhash0 libzstd-dev curl unzip xz-utils zstd
sudo bash ci/tcd.sh
cmake -S . -B native -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build native --parallel 4
ctest --test-dir native --output-on-failure
native/bbn-pack jobs all
native/bbn-pack benchmark /path/to/closed/cache --level 9
```

Set `BBN_READER` to the absolute path of the chartplotter executable before running CTest to include interrupted update, corruption, relocation and removal tests.

## Routing data

Chart packs built by the workflow include `routing.sqlite`. It holds simplified chart geometry that speeds up route search in Chartplotter and does not depend on the vessel. Entries are keyed by source fingerprint and geometry hash, and Chartplotter always checks a route against the full chart data. Readers from before this component ignore the file. Packs without it still work, because Chartplotter can prepare the outlines itself.

The generator prepares the data offline after the charts and verifies every checksum before packaging. The reports contain the `routing` and `routing-verify` times and `routing_bytes`. The manifest carries `routing_outline_schema`.

Generators that support `mesh_v1` also store portable triangle connectivity. The metrics then include `routing_mesh_schema`, `routing_triangles` and `routing_mesh_bytes`. The last one measures the graph payload before SQLite overhead and pack compression. Older generators produce outlines only.

Set the Actions variable `BBN_ROUTING_INDEX=false` to build without routing data. For a local build, add `--routing` to `bbn-pack build` to include it. Either choice changes the input digest of the chart packs, so they need a new review.
