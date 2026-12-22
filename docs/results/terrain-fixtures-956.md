# Terrain installation and public catalogue checks on December 22, 2026

## Offline terrain fixtures

The [native integration test](../../tests/terrain_e2e.cpp) ran on Linux amd64 with RAM-backed storage. We used the [build 956 reader](pacific-956.md) and a local C++20 build of [the exporter](https://github.com/bareboat-necessities/bbn-chartplotter/blob/454b01e536aefbdb38d4b09fb070f709bac06c19/src/app/support_export.cpp). All 134 application source files and headers listed by the local compiler matched the pinned Git blobs. The reader's bundled GEBCO grid and bootstrap database were the only terrain inputs. These results do not authorize any terrain release.

| Component | SHA-256 |
| --- | --- |
| Chartplotter executable | `525ee663456564c3353b2bfbd2bbc7632ceb399c402402b051b4ef2afd7bb222` |
| Local support exporter | `532734dcdaf8e5256cabf7f2153fd09b3027e4a505434cfb2a3569a693f96176` |
| GEBCO 2026 medium grid | `573db6982a6a162eb895202a2b80abc4f94ec86a18acc7ac979a628137e017be` |
| GEBCO bootstrap database | `a49df0d4292fd251e7cd83d8dc1bd4e6e7f7eefb7073db2806f3b664100f7692` |

The reader installed 17 independent regional masks through zoom 7 and the world pyramid through zoom 9 together. It verified all 18 after relocation to a Unicode path. The installed-only decoder checked 361,925 tile references. All 12,400 shared references matched the stored samples at the corresponding coordinates. The 349,525 unique coordinates include all world pyramid levels. This compares shared samples for identical inputs. Production must still check boundaries with regional enrichment.

The world fixture exported in 29.12 s and took another 5.00 s to verify and compress. It used 586,545,021 compressed bytes in 18 test volumes and 910,171,756 installed bytes. It used the bundled grid and test compression settings. Production requires a fresh full-resolution source check.

A separate New York fixture through zoom 12 covered 1,358 tiles in five volumes. It used 1,114,995 compressed bytes and 1,623,438 installed bytes. Installation took 0.086 s, relocation and verification took 0.084 s and decoding took 0.084 s. After each of three deliberately invalid updates (extent, index hash, per-level counts), the original revision remained verifiable.

## Public catalogue replay

We replayed the Brazil and Peru instruction manifests locally through [the publication verifier](../../tools/publish.cpp) with simulated GitHub API and download responses. The two-entry promotion matched its requested snapshot. The independent complete-catalogue check rejected the partial set. The verifier also rejected a stale revision, a wrong manifest digest, an unexpected download URL and an extra raster asset. No GitHub release was created in this test.

## Reader recovery

[Chartplotter #236](https://github.com/bareboat-necessities/bbn-chartplotter/pull/236) added a preflight for missing IHO media and recovery of verified files left by interrupted activation. Its [single Linux-generated reference](https://github.com/bareboat-necessities/bbn-chartplotter/actions/runs/51058537641) contained four manifests and 20 volumes. All four hosted jobs logged ZIP SHA-256 `439c273809079db51d627a2f74217a3b791dec5760a4d23a55353db24a492a88` and manifest list SHA-256 `542686353f8a3b9ac95bbe318db59d2a225512edd73ed67a192819b42466c6de`.

- [Linux amd64](https://github.com/bareboat-necessities/bbn-chartplotter/actions/runs/51058537641/job/157652987348)
- [Linux arm64](https://github.com/bareboat-necessities/bbn-chartplotter/actions/runs/51058537641/job/157652987361)
- [Windows amd64](https://github.com/bareboat-necessities/bbn-chartplotter/actions/runs/51058537641/job/157652987352)
- [Windows arm64](https://github.com/bareboat-necessities/bbn-chartplotter/actions/runs/51058537641/job/157652987481)

The [catalogue replay](https://github.com/bareboat-necessities/bbn-chartplotter/blob/3ac39e316d675de3ccf70cb7401480f5ca9b208a/tests/pack_reference/transport.cpp) exercised an unlisted NOAA bay with its matching relief and a new OSEA region. This reader-only change kept the generator and disk formats unchanged. No physical Raspberry Pi was measured.
