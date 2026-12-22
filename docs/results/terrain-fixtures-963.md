# Terrain fixtures after European repartitioning

The [build 963 reader](reader-963.md) installed the [terrain fixtures](../../tests/terrain_e2e.cpp) using the [updated paired masks](../../regions/README.md). All 135 application source files and headers used in the Linux amd64 support exporter's local compilation matched the Git blobs at `07e99c68a67a63a5719e44c3d126195007f52336`. The local executable SHA-256 was `a32109ba6f5dd48785eb7742dc50f148253bbe2e6ae3cf68a4c45dc40451ddd1`.

The bundled GEBCO medium grid and bootstrap database matched the [previous input hashes](terrain-fixtures-956.md). The trial installed all 17 regional masks through zoom 7 and world relief through zoom 9 in one registry. After relocation, the offline decoder checked 361,943 tile references at 349,525 unique coordinates. All 12,418 shared references had identical samples. The revised masks added 18 references to the previous fixture. No raw regional elevation products entered this test.

| Linux amd64 fixture | Compressed bytes | Installed bytes | Parts | Export s | Verify and compress s |
| --- | ---: | ---: | ---: | ---: | ---: |
| New York subset, 1,358 tiles | 1,114,995 | 1,623,438 | 5 | 0.50 | 0.07 |
| World, 349,525 tiles | 586,539,496 | 910,171,758 | 18 | 54.73 | 5.99 |

The New York subset took 0.37 s to install, 0.11 s to relocate and verify and 0.11 s to decode. The storage was disk-backed with concurrent activity. The small volumes deliberately exercise multipart installation. Each regional mask used the same medium world input. Production validation still requires the native full grid, complete regional source inventories and checks of the resulting enriched boundaries.
