# BBN prepared chart packs

This repository builds portable caches for [BBN Chartplotter](https://github.com/bareboat-necessities/bbn-chartplotter). A Linux amd64 worker generates one set of volumes per revision. Linux, Windows, Raspberry Pi 4 and Raspberry Pi 5 all receive those exact bytes. No CPU, OS, driver or GPU selector exists in the catalogue.

**Development status.** The [33 definitions](regions/catalog.json) describe the target inventory. Only validated revisions may appear in the [release catalogue](https://github.com/bareboat-necessities/bbn-charts-packs/releases/download/catalog-v1/catalog.json). Until the first promotion that URL can return 404. Check [Releases](https://github.com/bareboat-necessities/bbn-charts-packs/releases) for actual availability. No release sizes or hardware acceptance results are implied by the definitions.

**This product is not to be used for navigation.** Use official charts and publications for navigation. Check chart dates, survey quality, datum, prediction validity and each source's restrictions. OSEA is a community product. The EMODnet layer is for visual context and should never be used for navigation or safety at sea.

**Tides and currents are for evaluation only.** BBN distributes these packs free of charge. Do not use predictions to determine safe passage or under-keel clearance. The exporter combines NOAA CO-OPS with [Canadian IWLS water-level predictions](docs/support.md#canadian-iwls-predictions). Select `chartplotter --offline --hydro-provider canada` after installing `tides-currents`. The [Canadian IWLS conditions](docs/redistribution.md#canadian-water-levels) apply separately to Canadian derivatives. **Bareboat Necessities** is the organization licensee for those derivatives. No commercial use, sale, profit or navigation is permitted for IWLS derivatives. Read the [CHS notice](docs/CHS-NOTICE.txt).

| Collection | Chart selections | Terrain selections | Global |
| --- | ---: | ---: | ---: |
| NOAA ENC | 5 | 5 | |
| OSEA Europe including Africa and Middle East | 5 | 5 | |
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

For a USB installation keep the manifest and every volume together. A fresh profile also needs the verified IHO portrayal catalogue for vector packs. See the [reader guide](https://github.com/bareboat-necessities/bbn-chartplotter/blob/universal-packs-v1/docs/packs.md).

## Building and reviewing

- [Generator, weekly schedule, validation and rollback](docs/generation.md)
- [Portable format and installation](docs/format.md)
- [Terrain, shapes and predictions](docs/support.md)
- [Source rights and restrictions](docs/redistribution.md) and [credits](LICENSES/credits.md)
- [Benchmark measurements and limitations](docs/benchmarks.md)

Build the C++20 tools on Debian Trixie amd64 with the following commands.

```sh
sudo apt install build-essential cmake ninja-build pkg-config libcurl4-openssl-dev libssl-dev libgeos-dev libxml2-dev libsqlite3-dev nlohmann-json3-dev libxxhash0 libzstd-dev
cmake -S . -B native -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build native --parallel 4
ctest --test-dir native --output-on-failure
native/bbn-pack jobs all
native/bbn-pack benchmark /path/to/closed/cache --level 9
```

Set `BBN_READER` to the absolute path of the chartplotter executable before running CTest to include interrupted update, corruption, relocation and removal tests.
