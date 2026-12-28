# BBN Pack v5

An entry in the UTF-8 JSON catalogue is the manifest for one logical revision. The same JSON travels as an adjacent `ID.manifest.json` on removable storage. Production URLs resolve relative to the releases/download directory of bareboat-necessities/bbn-charts-packs, using `ID-v5-REVISION/NAME`. The reader uses the fixed GitHub HTTPS origin and ignores unrelated URL or script fields. The remote catalogue derives authentication from HTTPS. SHA-256 checks detect damaged bytes. There is no detached signature for removable media. Copy manifests only from trusted releases and compare them against the published catalogue before using untrusted storage.

The manifest pins the reader contract `bbn-cache-5`, four geographic shards, four shades, inventory schema 5, feature schema 11, mesh cache key `enc-pages-18` (page record ENCPAG15), terrain schema 3, safety settings, source identifiers and generator commit. Generation dates are ISO 8601 UTC. Sizes are bytes. Release IDs carry UTC generation time and a source fingerprint suffix. A new build number alone does not invalidate cached data.

## Version 5

The manifest and catalogue version is 5. The catalogue tag is `catalog-v5`.
The publisher and reader accept only this version. The chart feature schema,
terrain tile schema and upstream OSEA release have independent version numbers.

Every vector pack includes `routing.sqlite` and `depths.sqlite`, both with
SQLite user version 5. Routing uses one source dictionary and one geometry
table. Vertex masks encode simplified outlines. Triangles reference chart
vertices by delta-coded ordinal. Verification checks the reconstructed
coordinates, counts and checksums. Source features retain their precision.

## Byte stream

Concatenate volumes in manifest order and decompress one standard Zstandard frame. The decoder limits the window to 32 MiB. Each part carries its own digest and byte count and may split any record. Retrying recovers partial downloads. The current decoder restarts extraction at the beginning of the frame. Independent volume decoding and delta updates are not implemented.

| Field | Encoding |
| --- | --- |
| Magic | Eight bytes, ASCII BBNPAK5 followed by zero |
| Path length | Little-endian unsigned 32-bit integer, 1 to 1,024 bytes |
| File size | Little-endian unsigned 64-bit integer |
| Path | Relative UTF-8 using a restricted portable ASCII subset and forward slashes |
| Payload | Exactly the stated number of bytes |

Repeat from path length for exactly `file_count` records. No padding, links, timestamps, mode bits, directory entries or trailing bytes are permitted. The uncompressed stream including magic, headers, names and contents hashes to `content_sha256`. `installed_size` sums file bytes, excluding the local verification index and filesystem overhead. A virtual manifest contains zero volumes and uses its fixed ID as operation. Only the two supported raster IDs can enter that path.

Use an isolated closed cache. The writer checkpoints SQLite, returns databases to delete journal mode, runs integrity checks, excludes sidecars, and serializes files in sorted order. The client validates sizes and hashes, writes a staging directory and a compact local header index, and checks databases before changing the SQLite registry. Installation does not import feature rows. Existing revisions remain independent. The registry keeps active metadata, geographic bounds and retired revisions. Use the reader's verify command to recompute the stream digest from files on disk.

## Terrain coverage

The vector manifest records `chart_inventory_sha256` and `chart_depths`.
The chart reference index stores cell identity, fingerprint, datum, class,
ordinal and bounds. 3D resolves geometry and values in the active chart.
The terrain archive contains no chart index or spare world tiles. If the
chart is absent or unreadable, the viewer samples the finest covering
`world-3d` tile, up to zoom 9, without persisting the result.

Pack v5 encodes the 35 × 35 elevation samples as zigzag differences
modulo 65,536. The grid tag is 5. Low bytes precede high bytes and four
two-bit surface classes share a byte. The sample block is 2,758 bytes
before Zstandard, including the grid tag. This preserves every elevation,
missing value, halo and surface class. The underlying terrain SQL schema is
independent of the sample format.

The SHA-256 in `terrain_index_sha256` covers the exact bytes of `normalized-terrain-v5/runs.txt`. Each ASCII line has four decimal integers separated by one space and ends with LF. Fields are zoom, row, first column and last column (inclusive). Canonical ranges are sorted, disjoint and merged. Every child range has a complete parent range up to the single world root. `tiles_per_zoom` lists counts from zoom zero through `maximum_zoom`.

The publisher reconstructs these ranges from the catalogue geometry with the same edge halo and checks the digest and counts. The native installer checks the index, zoom counts and unique database coordinates before activation. A relocated installation undergoes a second independent check in the producer job. These checks establish coordinate coverage. Elevation accuracy and the visual continuity of adjacent rendered regions require separate validation.

## Portability checks still required

SQLite must support R-tree and FTS5. Verify relative generation references and shard routing with the same fixture on every target. Binary page layouts have size and offset assertions. Publication requires the same reference artifact to pass on native Linux and Windows, each on amd64 and arm64. Record optional physical Raspberry Pi measurements separately from hosted arm64 results. Review every change to persistent fields before advancing compatibility.

## Release schemas

The [manifest](../schemas/manifest-v5.json) and [catalogue](../schemas/catalog-v5.json) describe production JSON. The publisher also checks canonical identifiers, correspondence between volume names and IDs, contiguous numbering, sizes, checksums, rights and consistent source snapshots. The reader checks its supported subset and tests the installed databases. Test fixtures use synthetic revision labels and are ineligible for publication.

The writer checks independent SQLite databases on up to four worker threads. Committed WAL pages are checkpointed before hashing. Database links are rejected because checkpointing modifies the database. Regular non-database source aliases are serialized as independent file records. Symbolic links and special files are rejected.
