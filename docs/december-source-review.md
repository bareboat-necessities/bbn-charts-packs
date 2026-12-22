# Distribution decisions for the December 2026 source snapshots

Reviewed for Chartplotter [ec5f23d](https://github.com/bareboat-necessities/bbn-chartplotter/commit/ec5f23de2857e877600168ad53d6bdf4fa49ef14) and [pack toolchain 687ed40](https://github.com/bareboat-necessities/bbn-charts-packs/tree/687ed40959d4c0b4fd4f085624673eeac53ee873). These are BBN distribution decisions for specified inputs. They grant no third-party rights. A source decision alone cannot promote a release. The publisher also requires the matching build and platform evidence in [reviews.json](../reviews.json). See [conditions and disclosures](redistribution.md).

## NOAA ENC

Approve NOAA-origin ENC material for distribution **only with recipient acceptance and origin disclosure** under [section 3](https://charts.noaa.gov/ENCs/Agreement.shtml). The publisher accepted responsibility for the modified product. Retain the [agreement](../LICENSES/NOAA-ENC.txt), edition dates, origin, changes and unofficial status. The viewer requests assent before installation.

The earlier review excluded direct public volumes. The [NOAA downloader](https://charts.noaa.gov/ENCs/ENCs.shtml) links the agreement and explicitly supports both ZIP downloads and scripted acquisition. Section 3 requires display, recipient acceptance and origin disclosure. It does not prescribe authentication, a particular server or encryption. BBN distributes only its own prepared containers under the same acceptance requirement for access to their chart contents. Publish the full agreement and origin on each release page, include the notice with the payload, identify the requirement in the manifest, and gate download and extraction in the native reader. Anyone using another extractor must read and accept the agreement before accessing the contents. A public link cannot prove that an external extractor's operator accepted the terms. This review adopts conditional public container distribution and does not claim official NOAA certification or individual assent for every recipient. Check the actual exchange-set agreement and third-party notices for each build. The [Pacific run](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/50972692471/job/157363015499) recovered all 444 prepared identities after relocation and matched five visual comparisons. Those results do not settle the distribution issue.

## Shoreline

Approve OSMSHP 2024.4 land polygons under the [OpenStreetMap licence](https://www.openstreetmap.org/copyright) and [ODbL 1.0](https://opendatacommons.org/licenses/odbl/1-0/). See [source polygon terms](https://osmdata.openstreetmap.de/data/land-polygons.html) and [edition catalogue](https://raw.githubusercontent.com/chartcatalogs/catalogs/master/OSMSHP_Catalog.xml). The reviewed catalogue SHA-256 is `0119302102ff115f239371dd155f2dd7103e2d62c01cede74ca3d024a9311266`. Check the four selected archives and individual mesh fingerprints before approving a build. The upstream catalogue also lists another level. Chartplotter installs Low through Full only. Retain visible credits, the licence URL and machine-readable adapted database access without additional restrictions.

## OSEA

Approve only these v6 catalogue snapshots. Each embeds the same OSMSHP edition and credits. [OpenSeaMap database features](https://www.openseamap.org/index.php?id=imprint&L=1) share the ODbL terms. No rendered OpenSeaMap tiles are included. [Natural Earth](https://www.naturalearthdata.com/about/terms-of-use/) supplies public-domain context. Ship the matching catalogue, [notices](../LICENSES/OSEA-NOTICES.md) and reusable database, preserve the on-map credit and explain the selection and re-encoding.

| Collection | Catalogue SHA-256 | Separate depth products |
| --- | --- | --- |
| Australia | `ce19bc5c28a8793a65a276570da7e95719910d1abcf8707cd246292dce32f765` | None declared |
| Japan | `681a8166fc2f90afb86598ad5609ac525e529a246a821a032056c3a08572c427` | None declared |
| Europe | `0c4ffdc7812034704408fb9fed7937c6720344aec3e0afa5d204c937b8b73e38` | [Keller et al. 972152](https://doi.pangaea.de/10.1594/PANGAEA.972152) and [972153](https://doi.pangaea.de/10.1594/PANGAEA.972153) |

Both independent European records specify [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/). Keep survey authors, dates, DOIs, licence links, elevation sign change, projection change, contour generation, MSL datum and historical survey warnings. New supplements including Dutch grids require a new review. No Dutch inland ENC exchange is approved here.

## Portrayal

Approve BBN's feature geometry, placement dimensions, atlas coordinates and references to the separately acquired [S-101 catalogue](https://registry.iho.int/cmm/downLoad.do?idx=1138) with SHA-256 `33cd0ac8bb883eb4484ab8c7e538f6701247e28ce02abd45326d50412bbbce6c`. This decision relies on separation of the assets. It does not authorize distribution of IHO artwork, rule files, signed archives, reconstructed symbols, fonts or texture pixels.

The pinned [symbol emitter](https://github.com/bareboat-necessities/bbn-chartplotter/blob/ec5f23de2857e877600168ad53d6bdf4fa49ef14/src/portrayal/points/symbol_output.cpp#L156-L182) references rectangles in an atlas. The [mesh writer](https://github.com/bareboat-necessities/bbn-chartplotter/blob/ec5f23de2857e877600168ad53d6bdf4fa49ef14/src/charts/cache.cpp) stores numeric geometry and display metadata. The [export allowlist](../tools/build.cpp) excludes the portrayal cache. The reader obtains artwork independently. Any exporter or writer change requires another check.

## Regional relief

Approve derivatives sourced exclusively from the [GEBCO 2026 public grid](https://www.gebco.net/data-products/gridded-bathymetry/terms-of-use) and unannotated US government [NOAA CRM](https://www.ncei.noaa.gov/products/coastal-relief-model) data, subject to the source credits and disclaimers. Review every actual grid, version, datum and contributing survey. Do not infer permission for individual surveys from an aggregate grid. Mixed inputs must satisfy all their own conditions.

[Copernicus DEM](https://dataspace.copernicus.eu/sites/default/files/media/files/2025-06/copernicus_contributing_mission_data_access_v2_cop_dem_licenses.pdf) requires the adapted-data credits and the prescribed downstream liability notice for each relevant product. The original terrain notice lacked the liability language. The [updated terrain notice](../LICENSES/TERRAIN.md) adds it for both products. Exclude earlier builds. Require the new notice digest and separate inspection of every contributing layer. The same restriction applies to unlisted sources and unresolved datum or survey records.

## Australia Other

[Native build and verification](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/50972692471/job/157363015463) used the Australia snapshot above. All 3,582 eligible charts were assigned across the collection. This region selected 261 charts spanning five usage bands and 5,702 features. The prepared and relocated inventory JSON files matched byte for byte. All five visual comparisons matched. The report recorded 36,059,299 compressed bytes, 43,988,184 installed bytes, 0.45 s installation and 0.16 s verification on hosted Linux amd64. No physical Pi performance is implied.
