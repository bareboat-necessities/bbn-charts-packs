# BBN prepared chart packs

This repository builds portable caches for [BBN Chartplotter](https://github.com/bareboat-necessities/bbn-chartplotter). A Linux amd64 worker generates one set of volumes per revision. Linux, Windows, Raspberry Pi 4 and Raspberry Pi 5 all receive those exact bytes. No CPU, OS, driver or GPU selector exists in the catalogue.

**Development status.** The [41 definitions](regions/catalog.json) describe the target inventory. Only validated revisions may appear in the [release catalogue](https://github.com/bareboat-necessities/bbn-charts-packs/releases/download/catalog-v5/catalog.json). Until the first promotion that URL can return 404. Check [Releases](https://github.com/bareboat-necessities/bbn-charts-packs/releases) for actual availability. No release sizes or hardware acceptance results are implied by the definitions.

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

**Pack v5** requires a matching Chartplotter build and a new catalogue. Replace earlier packs before using the new reader offline.

```sh
chartplotter --update-packs
```

**Scotland.** Scotland north of 57.5 degrees north, with Orkney, Lewis, Harris and the Moray Firth, moves from `osea-europe-britain` to `osea-europe-norway`. An installed Britain pack keeps its area until you update it. The 3D packs move the same area. Download the Norway pack with its 3D pack before you update:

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

## Routing and relief

All v5 vector packs include compact routing data. Generation prepares and
verifies it offline, then records file bytes, encoded outline and mesh
bytes, triangle counts and elapsed time. The original chart is the source
for both routing validation and 3D depth observations.

A regional 3D build prepares terrain once. It needs no second chart build,
standalone soundings database or copy of the world grid. Install the matching
chart for regional detail and `world-3d` for global coverage. See the
[storage format](docs/format.md).
