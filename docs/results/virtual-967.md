# Build 967 virtual provider trials

On December 22, 2026 both freshly generated directories contained exactly one manifest. [Build 967](reader-967.md) used the existing provider operations. Each manifest disabled redistribution, declared zero files, zero prepared download and installed bytes, no components or volumes, and the SHA-256 of empty content. Comparing the complete JSON with the [previous trials](virtual-963.md) found changes only to the generator, revision, generation timestamp and input fingerprint.

The Linux amd64 test compared every supported ID with the direct acquisition log, moved each installation to a Unicode directory, verified it offline and removed it independently. Provider download and preparation time are combined. Storage includes the registry. These are local measurements.

| Instructions | Supported IDs acquired | Indexed footprints | Provider and install s | Local bytes | Verify s |
| --- | ---: | ---: | ---: | ---: | ---: |
| Brazil | 550 / 550 | 616 | 57.193 | 537,230,118 | 1.397 |
| Peru | 104 / 104 | 104 | 38.974 | 319,528,173 | 0.184 |

## Brazil

The [snapshot](https://github.com/chartcatalogs/br_rnc_archive/releases/tag/2025-11-13) again reported six entries outside its supported index (2140, 233, 2791, 2792, 4361A and 702). The instructions retain the DHN/CHM credit, commercial restrictions and navigation warning.

* Input SHA-256 `404005b919a9d66e36cb93d77d4d08b50f29c58a6ecf64574a0060566cb38460`
* Trial manifest SHA-256 `11ecc21a2496b5d8135239038fc61df4ea7f347063e5e9688fd0eddb65af510f`
* Sorted ID list SHA-256 `acc75f6e6b1527bad4eaba5c7916c1d93acbbc62c70b5997403cc682a66f1e7b`

## Peru

Both provider page hashes match the reviewed [DHN](https://www.dhn.mil.pe/portal/cartas-raster) and [SEHINAV](https://www.dhn.mil.pe/sehinav/index.php?seccion=carta_bsb) inputs. Keep the agency credits, commercial restrictions and navigation warning.

* Input SHA-256 `0ed9eeb9befa733875f77e59ee5fc26e0f5040b5e3540d67da65f9f155e0c47b`
* Trial manifest SHA-256 `92623d0e142b0d5d712f37dec41852d0ef9a2c09131661e746d118353a7c43e5`
* Sorted ID list SHA-256 `fe3215547d4e2b29bbab17ba5a0bdba8e1e52c0fc0b8e63dfaa7d226362501e5`

Only these acquisition instructions are cleared. Distribution excludes provider images, source archives and prepared raster data. Verify the actual GitHub Release manifests separately after publication.
