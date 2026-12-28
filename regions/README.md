# Regional coverage

[Catalogue](catalog.json) · [Selection map](coverage.svg) · [Planner](../tools/coverage.cpp)

![Region masks by collection over a land map with a longitude and latitude grid](coverage.svg)

Each vector chart entry and its relief entry share the same GeoJSON MultiPolygon,
in WGS 84 longitude and latitude degrees. The masks select charts. Availability,
survey quality and detail depend on the upstream data. Use an approved system for navigation.

The grey land and its coastline only help to find a region on the map. They are
no chart data and do not affect which charts a pack contains.

`world-3d` uses the global `world-shapes` mask. It provides relief independently of the two virtual raster downloads.

The Atlantic coast, Puerto Rico and the US Virgin Islands stay in `noaa-east`. Select `noaa-gulf` for the Gulf of Mexico from Texas to western Florida. The boundary follows the Florida peninsula and the Straits of Florida. Select both for a passage around the Keys. On the snapshot below, 36 cells span both masks and their union preserves all 3,675 original East cells.

Select `noaa-west` for California, Oregon and Washington. Select `noaa-north` for Alaska, the Aleutians, the Bering Sea and Arctic coverage on both sides of the date line. Two boundary cells occur in both selections. Together they preserve all 2,116 cells from the former combined region.

## Source inventory check on 21 December 2026

The planner checked the following upstream snapshots before compilation. Counts
refer to logical chart cells. Prepared and installed coverage need independent
checks against the plan. A shared reference counts each additional assignment
of a cell to a neighbouring region.

| Source | Unique cells | Additional shared references | Unassigned | Catalogue SHA-256 |
|---|---:|---:|---:|---|
| [NOAA ENC](https://www.charts.noaa.gov/ENCs/ENCProdCat_19115.xml) | 7,114 | 821 | 0 | `9169c111a16bd0219dc2414a193280cec0bc4f10f6f01d459822ce9d9e3913b8` |
| [OSEA Europe](https://github.com/bareboat-necessities/osm-chart-tiles/releases/download/tiles-europe-catalog-v6/catalog.json) | 19,281 | 813 | 0 | `0c4ffdc7812034704408fb9fed7937c6720344aec3e0afa5d204c937b8b73e38` |
| [OSEA Japan](https://github.com/bareboat-necessities/osm-chart-tiles/releases/download/tiles-japan-catalog-v6/catalog.json) | 1,633 | 0 | 0 | `681a8166fc2f90afb86598ad5609ac525e529a246a821a032056c3a08572c427` |
| [OSEA Australia](https://github.com/bareboat-necessities/osm-chart-tiles/releases/download/tiles-australia-catalog-v6/catalog.json) | 3,582 | 77 | 0 | `ce19bc5c28a8793a65a276570da7e95719910d1abcf8707cd246292dce32f765` |

| Region | Logical cells or indexed raster sheets | Matching relief |
|---|---:|---|
| noaa-east | 2,601 | noaa-east-3d |
| noaa-gulf | 1,110 | noaa-gulf-3d |
| noaa-lakes-rivers | 1,662 | noaa-lakes-rivers-3d |
| noaa-west | 925 | noaa-west-3d |
| noaa-north | 1,193 | noaa-north-3d |
| noaa-pacific | 444 | noaa-pacific-3d |
| osea-europe-norway | 3,068 | osea-europe-norway-3d |
| osea-europe-straits | 1,637 | osea-europe-straits-3d |
| osea-europe-finland | 2,984 | osea-europe-finland-3d |
| osea-europe-britain | 3,762 | osea-europe-britain-3d |
| osea-europe-north-sea | 444 | osea-europe-north-sea-3d |
| osea-europe-southwest | 5,702 | osea-europe-southwest-3d |
| osea-europe-southeast | 2,497 | osea-europe-southeast-3d |
| osea-australia-east | 1,490 | osea-australia-east-3d |
| osea-australia-west | 1,908 | osea-australia-west-3d |
| osea-australia-other | 261 | osea-australia-other-3d |
| osea-japan | 1,633 | osea-japan-3d |
| brazil-raster | 550 | — |
| peru-raster | 104 | — |

The pinned Brazil snapshot has 616 panel footprints across 550 indexed chart IDs.
The six sheets 4361A, 2140, 233, 2791, 2792 and 702 lack supported horizontal
datum metadata and are absent from both the BBN geographic and member indexes.
The union retains all 616 supported footprints. Peru starts with 104 indexed IDs
and may discover additional sheets. Verification compares inventory identities,
so adding a different chart cannot hide a missing indexed one.

Upstream catalogue sizes sum to 789,319,963 bytes of active individual NOAA
ZIPs, 84,166,232 bytes of Japan packages, 79,292,667 bytes of Australia
packages and 810,590,182 bytes of Europe packages plus 2,301,457 bytes
of unique depth assets. These totals exclude catalogue files. The consolidated
NOAA archive and the prepared BBN downloads have different sizes.

The two worldwide entries are `world-shapes` and `tides-currents`.
The virtual entries use BBN's indexed sheet envelopes. Each original provider
controls availability. A missing size means that acquisition has yet to be measured.

## Coverage planner performance

One timed run per collection on a shared Linux amd64 development machine,
including process startup, parsing, hashing, partitioning and writing the plan.
Inputs were the local snapshots above. Peak resident memory comes from Linux
wait4. The C++20 build used GCC with -O2 and GEOS 3.13.1. The previous
implementation used Python 3.12 and Shapely with GEOS 3.14.1. The complete
parsed plans were equal, including every revision and normalized footprint hash.
These measurements cover planning only. Downloads, chart compilation,
installation and Raspberry Pi performance require separate measurements.

| Collection | Previous time | C++ time | Previous peak KiB | C++ peak KiB |
|---|---:|---:|---:|---:|
| NOAA | 5.348 s | 0.715 s | 207,928 | 18,116 |
| Europe | 1.066 s | 0.561 s | 67,128 | 62,112 |
| Japan | 0.231 s | 0.048 s | 33,492 | 14,132 |
| Australia | 0.365 s | 0.112 s | 37,400 | 19,492 |

## Reproduce the checks

The native coverage tools require C++20, libxml2, GEOS C (3.13 or newer for
the map generator), OpenSSL and nlohmann JSON. Install the repository build
dependencies and run from the project root. Passing a chartplotter checkout to
`region_map` also refreshes the indexed raster masks and the paired
terrain geometry. Without that argument it only redraws the map.
The commands check the current OSEA 7 catalogues, whose plans differ from the
December 21 table above. That table can no longer be reproduced: the OSEA 6
catalogues with its checksums were replaced by later ones.

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --target region_map coverage test_coverage
build/region_map ../bbn-chartplotter
ctest --test-dir build -R '^coverage$' --output-on-failure
curl -fLO https://www.charts.noaa.gov/ENCs/ENCProdCat_19115.xml
curl -fLO https://www.charts.noaa.gov/ENCs/ENCProdCat.xml
build/coverage --collection noaa --source ENCProdCat_19115.xml \
    --active ENCProdCat.xml --output noaa-plan.json
for collection in japan australia europe
do
    curl -fL "https://github.com/bareboat-necessities/osm-chart-tiles/releases/download/tiles-${collection}-catalog-v7/charts.json.zst" -o "${collection}.json.zst"
    build/coverage --collection "${collection}" --source "${collection}.json.zst" --output "${collection}-plan.json"
done
```

The map reads its land from [land.json](land.json), a simplified copy of the
[Natural Earth](https://www.naturalearthdata.com/about/terms-of-use/) 1:50m land
that BBN Chartplotter bundles as its base map. Natural Earth is in the public
domain. Lakes above 0.9 square degrees are cut out, because the Great Lakes and
Ladoga help to recognise their regions. To rebuild the file, install GDAL with
SpatiaLite and jq, and run

```sh
source=https://raw.githubusercontent.com/nvkelso/natural-earth-vector/v5.1.2/geojson
curl -fLO "$source/ne_50m_land.geojson" -fLO "$source/ne_50m_lakes.geojson"
ogr2ogr -f SQLite -dsco SPATIALITE=YES ne.sqlite ne_50m_land.geojson -nln land -nlt PROMOTE_TO_MULTI
ogr2ogr -update ne.sqlite ne_50m_lakes.geojson -nln lakes -nlt PROMOTE_TO_MULTI
ogr2ogr -f GeoJSONSeq /vsistdout/ ne.sqlite -dialect sqlite -explodecollections -sql "
    SELECT ST_SimplifyPreserveTopology(ST_Difference(l.g, k.g), 0.05) FROM
        (SELECT ST_Union(geometry) AS g FROM land) AS l,
        (SELECT ST_Union(geometry) AS g FROM lakes WHERE ST_Area(geometry) > 0.9) AS k" |
    jq -rn '"{\"type\":\"MultiPolygon\",\"coordinates\":[",
        ([inputs.geometry.coordinates | map(map(map(. * 100 | round / 100))) | tojson] | join(",\n")), "]}"' > regions/land.json
```

The [NOAA active list](https://www.charts.noaa.gov/ENCs/ENCProdCat.xml)
has 124 cancelled entries in this snapshot. The ISO catalogue marks those
entries as completed but supplies no polygons. The planner requires matching
active IDs and edition/update numbers before accepting the result. It uses
GML rings, holes and exclusions, unwraps consecutive longitudes, and splits
at the date line. The BBN version 2 cached WKB index is also accepted.

OSEA band 4 and 5 views share the same tile and optional depth asset. The
planner reconstructs tile footprints from the integer grid in the v7 reader.
Shared source packages can be fetched once per build by asset digest.
The live Japan and Australia catalogues checked above contained no depth
references. New depth references appear in the plan when providers publish them.

Each chart with positive-area intersection belongs in every intersected
region. A chart is always kept whole. Expansion beyond the existing masks
fails planning and requires revising the masks in `regions/catalog.json` and
rerunning the map generator with the chartplotter checkout. A newly published source must never silently
disappear from a pack. The masks are deliberately conservative near borders.

Use `--prepared records.json` to compare a complete set of independently
exported records. The file must map each regional pack ID to its cells, each
keyed by logical ID with `revision`, `bands`, `depth` (asset name or null)
and `footprint_sha256` (normalized little-endian WKB). A revision, band,
footprint, depth reference, missing cell or extra cell mismatch fails the check.

## European chart selections

The December 22 repartition uses the existing v6 grid, logical band pairs,
source archive sizes and feature counts to distribute the work. A densely
charted Dutch tile can contain far more features than an offshore tile.
The [enriched European catalogue](../docs/results/europe-72.md) contains 19,283 IDs.
The masks retain all five bands and all depth references across 20,061 regional
entries, including 778 shared references. The eight vectors and their eight
relief packs use identical paired masks. Earlier tables above describe prior snapshots.
These counts use the December 24 catalogue
`ffd0c7f5ef7efdee1c501836795ee35771252deb6d7a0d27db0e3e2fe0784260`.
The OSEA 7 catalogue of December 25 has the same chart IDs. The counts use the
borders of December 27.

| Selection | Chart IDs |
| --- | ---: |
| Norway | 1,378 |
| Norway North | 3,455 |
| Straits | 1,369 |
| Finland | 1,872 |
| Britain | 3,344 |
| North Sea | 444 |
| Southwest | 5,702 |
| Southeast | 2,497 |

* Norway covers the Norwegian coast and offshore waters south of 65° N, including Trøndelag. It also covers Scotland north of 57.5° N, Orkney, Shetland and the Faroes. The Moray Firth, the Pentland Firth, Lewis and Harris are part of it.
* Norway North covers the Norwegian coast north of 65° N, Iceland, Jan Mayen and East Greenland. It also covers eastern Finnmark, Murmansk and the Barents and Kara Seas north of 68° N. The former Norway selection reached 2,478,959,548 compressed bytes with the December 23 tiles, so it was divided at 65° N. Select both for the whole Norwegian coast.
* Straits includes both shores of the Skagerrak, Oslofjord, Denmark, Sweden and the western Baltic. It ends at 68° N. Stavanger and its approaches stay in Norway.
* Finland covers the eastern Baltic, Finnish lakes, Ladoga, Onega and the White Sea south of 68° N.
* Britain covers Great Britain south of 57.5° N, Ireland, the Channel, northern France and Paris. Inverness and most of Skye are part of it. Select Norway as well for a passage around Scotland. It also covers the western Dutch approaches off Zeeland and Rotterdam west of 4° E.
* North Sea covers Amsterdam, the Dutch coast east of 4° E, Germany and central European waterways. For all [Dutch grid coverage](../docs/results/north-sea-967.md), select both Britain and North Sea.
* Southwest includes Iberia, the Atlantic islands and the western Mediterranean.
* Southeast includes the Adriatic, Black Sea, Africa and the Middle East.

### Finding Polish charts

| Location | Pack containing the location |
| --- | --- |
| Świnoujście and Szczecin | `osea-europe-north-sea` |
| Ustka, Hel, Gdynia and Gdańsk | `osea-europe-straits` |
| Giżycko and Mikołajki | `osea-europe-finland` |
| Warsaw | `osea-europe-southeast` |

Choose both North Sea and Straits for the Polish coast. The masks describe regional selection. Detail depends on which quarter-degree tiles OSEA publishes in that edition. A B4 tile supplies separate Approach and Harbor views. B1 and B2 tiles span 15° and 5° respectively and can be shared across several packs. Their presence alone does not imply B4 or B5 coverage.

On December 24 upstream added deeper contour levels and the packs grew by about
2 to 3%. Britain then reached 2,026,471,890 bytes, Straits 1,999,212,847 to
2,000,603,494 and Finland 1,980,595,980. The three gave their northern strips to
the two Norway selections, which had room. No area was lost and no selection was
added.

On December 27 the routing data made the other European packs 10 to 19% larger. Britain
then exceeded 2 GB at the normal compression level. The slower second attempt
reached 1,952,381,851 bytes. Britain gave its strip between 57.5° N and 59.5° N
to Norway, which was the smallest neighbour. The border follows the edge of the
0.25° chart grid. `former.json` holds the previous definitions until neither
`catalog.json` nor `previous.json` in the public catalogue uses them.

The former North, Northwest and Africa/Middle East pilots predate the first
public catalogue. Their sizes cannot be used as download sizes for these
selections. Each new European vector pack must total less than 2,000,000,000
compressed bytes, including every volume. A failed size check blocks release
and retains the complete coverage report for repartitioning.
