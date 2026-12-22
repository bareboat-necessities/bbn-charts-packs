# Virtual provider trials with build 963

Both manifests were regenerated with the [validated reader](reader-963.md) on December 22, 2026. The only changes from build 956 were the generator, input fingerprint, generation date and revision. Each directory held just the JSON manifest. Each specified the matching built-in operation, disabled redistribution, empty components and volume list, zero files, empty-content SHA-256 and zero prepared payload bytes. Provider downloads and local installations do consume space.

| Operation | Matched IDs | Indexed footprints | Provider download and install s | Installed bytes including registry | Relocated offline verify s |
| --- | ---: | ---: | ---: | ---: | ---: |
| brazil-raster | 550 / 550 | 616 | 58.612 | 537,230,094 | 0.585 |
| peru-raster | 104 / 104 | 104 | 35.468 | 319,528,593 | 0.182 |

The reader acquired the data directly, installed the supported charts, verified them after relocation to a Unicode path and removed each pack independently. The sorted IDs from the provider logs matched every indexed ID. These Linux amd64 workspace measurements include local preparation and concurrent work. The regional pilots used the same public provider instructions as the [previous review](pacific-956.md).

## Brazil

The [Brazil snapshot](https://github.com/chartcatalogs/br_rnc_archive/releases/tag/2025-11-13) retains its DHN/CHM attribution, commercial use restrictions and navigation warning. The provider reported six additional entries outside its supported index (2140, 233, 2791, 2792, 4361A and 702). These do not count towards the 550 supported charts.

* Input SHA-256 `6566a7e649d2e23a08abd5574831e1c4a1b5b07fbdb659bad2920dcef8918cde`
* Manifest SHA-256 `688b78fbdbff5d2e4f297c4042dba058a18bd69fb7bf7e8e3f7ca0413458506e`
* Sorted ID list SHA-256 `acc75f6e6b1527bad4eaba5c7916c1d93acbbc62c70b5997403cc682a66f1e7b`

## Peru

The instructions retain both DHN and SEHINAV credits, commercial restrictions and the navigation warning. The current provider catalogue fingerprints matched the reviewed [DHN](https://www.dhn.mil.pe/portal/cartas-raster) and [SEHINAV](https://www.dhn.mil.pe/sehinav/index.php?seccion=carta_bsb) pages.

* DHN SHA-256 `b4c7c29e14185e912ba2c43355b857c9439cc81f1a46c9e448178d2c33725138`
* SEHINAV SHA-256 `4137e232b2b92bffb91fa707a8947bfc0362f7e4abf46f3c6e7d44e4bde69c43`
* Input SHA-256 `d7691649d0d07f0bc238765c16cf5cb94fb5e238d80c838d845ea91b4c3bf239`
* Manifest SHA-256 `827362bf74fc0036a71c104b43a9afe83996fdc788572137cdfe964bfc7f6285`
* Sorted ID list SHA-256 `fe3215547d4e2b29bbab17ba5a0bdba8e1e52c0fc0b8e63dfaa7d226362501e5`

The review covers distribution of these two instructions alone. No chart sheet, BSB/KAP archive or prepared raster cache accompanies either manifest.
