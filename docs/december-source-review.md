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

## Australian OSEA v6 inputs on 22 December

The [Australian catalogue](https://github.com/bareboat-necessities/osm-chart-tiles/releases/download/tiles-australia-catalog-v6/catalog.json) with SHA-256 `1d0f29bdbe3798154d07c6ccd656db2c4d34375bf7805e247baf46ee4c9903fc` has 3,582 tiles. Its 414 depth references include 346 Australia-only, 53 Perth-only, 3 combining both grids and 12 GEBCO. All three layers are modeled and use mean sea level. They must stay out of navigation and safety calculations. The reader in [Chartplotter #233](https://github.com/bareboat-necessities/bbn-chartplotter/pull/233) accepted this catalogue and checked the source identifiers, bands, data hashes and datum against its modeled depth rules. The older reader at 187a0f4 rejected the depth references.

[Geoscience Australia 250 m](https://ecat.ga.gov.au/geonetwork/srv/api/records/7ff1f558-8ef4-427b-9696-007b76aab2c6) and [Perth 30 m](https://ecat.ga.gov.au/geonetwork/srv/api/records/61a348f7-077f-476a-b8a2-b8e3feb2a304) list CC BY 4.0 for the compilations. The [GEBCO terms](https://www.gebco.net/data-products/gridded-bathymetry/terms-of-use) apply to the fallback grid. Keep the [credits, transformation description, warnings and disclaimers](../LICENSES/OSEA-NOTICES.md). This scope covers derived depth areas and contours in that catalogue. It excludes redistribution of individual survey inputs.

| Layer | Upstream input SHA-256 recorded in the catalogue |
| --- | --- |
| AusBathyTopo Australia | `4f1409ce9edcd451a850611791c300eeb383d905ce48fa1823a9b8ca5e6ddec6` |
| AusBathyTopo Perth | `a8d2b62d9d530042c00d7520e09e57defe6109d00300fa34cf6dbcc40843aeb9` |
| GEBCO 2026 | `145618156590f79021fb179084c5f03a958cf09ee3e5843dc30977ea87b8e7d2` |

The input hashes above are catalogue declarations checked against Chartplotter. BBN downloads and verifies OSEA packages and depth companions. No independent download of the raw gridded surveys was used for this review. Publication still requires successful preparation and verification, exact build approval and native reader evidence. The same source decisions apply to terrain that uses an Australian overlap, including NOAA Pacific.
