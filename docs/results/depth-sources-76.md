# OSEA depth sources added on 23 December 2026

[Upstream PR 76](https://github.com/bareboat-necessities/osm-chart-tiles/pull/76) adds 155 bathymetry registry entries: 86 for Australia, 50 for Europe and 19 for Japan. The 40 earlier entries keep their source and licence fields. All three regional catalogues were then rebuilt with the extra chart objects from [upstream PR 78](https://github.com/bareboat-necessities/osm-chart-tiles/pull/78). The first summary of each region describes the catalogue of 23 December 2026. Later versions follow it, and the last one listed is bound. Pack approvals stay in `reviews.json`.

We read the licence on the provider's own page, API or DOI record on 23 December 2026, except where a row says otherwise. The [bundled notices](../../LICENSES/OSEA-NOTICES.md) include the upstream text at the same revision, plus the Darwin Harbour notice.

| Review ID | Source | Registry entries | Licence |
| --- | --- | ---: | --- |
| `nied-gttm-2020` | [NIED GtTM and Whole Japan 2020](https://doi.org/10.17598/NIED.0021) | 15 | CC BY 4.0 |
| `gmrt-2026` | [GMRT synthesis](https://www.gmrt.org/about/terms_of_use.php) | 12 | CC BY 4.0 |
| `ausseabed-grids-2026` | [Geoscience Australia ecat](https://ecat.ga.gov.au/) survey grids | 42 | CC BY 4.0 |
| `ga-darwin-2012` | [Darwin Harbour 2010–2011](https://ecat.ga.gov.au/geonetwork/srv/api/records/13e25bed-e904-8e8d-e053-10a3070a2e6d) | 1 | CC BY 4.0 on the current record |
| `csiro-estuaries-2025` | [CSIRO Queensland estuaries](https://doi.org/10.25919/1xzm-pw88) | 6 | CC BY 4.0 |
| `imas-eez-2026` | [IMAS Australian EEZ compilation](https://doi.org/10.25959/Y9VF-V723) | 27 | CC BY 4.0 |
| `nsw-oeh-2015` | [NSW OEH multibeam surveys](https://portal.aodn.org.au/api/v1/ogc/collections/60160b01-8ffc-45ce-a6f4-ee70ce391ec6) | 5 | CC BY 4.0 |
| `victoria-nearshore-2009` | [Victorian nearshore 20 m](https://discover.data.vic.gov.au/dataset/victorian-coastal-nearshore-bathymetry-20m-resolution-dem-5m-contours) | 1 | CC BY 4.0 |
| `bsh-terrain-2026` | [BSH terrain models](https://gdi.bsh.de/en/feed/Elevation-Bathymetry.xml) | 3 | dl-de/by-2-0 for 50 m, CC BY 4.0 for 10 m |
| `baw-trave-2023` | [DGM Trave 2023](https://doi.org/10.48437/0bda38-efde51) | 1 | CC BY 4.0 |
| `trilawatt-2021` | [TrilaWatt topography](https://doi.org/10.48437/366eab-3640c8) | 3 | CC BY 4.0 |
| `emodnet-hr-2026` | [EMODnet](https://emodnet.ec.europa.eu/en/terms-use-emodnet-online-services-data-and-data-products) Venice, Kiel and Corinth products | 3 | CC BY 4.0 |
| `shom-coastal-2026` | Shom coastal models | 10 | [Licence Ouverte](https://www.etalab.gouv.fr/licence-ouverte-open-licence/) |
| `infomar-2026` | [INFOMAR](https://data.gov.ie/dataset/infomar-seabed-survey-bathymetry-multi-beam-and-lidar) | 22 | CC BY 4.0 |
| `jncc-bassurelle-2013` | [JNCC and Cefas Bassurelle Sandbank](https://www.data.gov.uk/dataset/e4f61719-29a8-42cd-840e-c60c7f04c76b/processed-multibeam-data-from-bassurelle-sandbanks-csac-sci) | 2 | OGL v3.0 |
| `no-kartverket-50m` | Kartverket 50 m, Bodø and Harstad windows | 2 | CC BY 4.0, reviewed earlier |

* Several Australian Hydrographic Office records mention a restricted licence. It covers separate full-resolution surfaces that must be requested. The registry uses the public CC BY 4.0 files.
* BSH's feed gives Datenlizenz Deutschland 2.0 for the 50 m models, while GovData lists CC BY 4.0. We follow the feed, including its change notice.
* The data.gouv.fr pages for the Shom models were not reachable. We used Shom's own product catalogue, which gives the licence and citation for each model.
* The Bodø and Harstad windows use the same Kartverket metadata record and coverage as the nine reviewed windows.
* The [Darwin Harbour archive](https://d28rz98at9flks.cloudfront.net/83182/83182_esri_ascii.zip) carries a 2012 notice in `metadata/disclaimer.txt`. It permits reproduction, distribution and adaptation when the notice and acknowledgement are kept, and bars sublicensing and misleading use. The current official record gives CC BY 4.0. We ship the notice in full and grant no sublicence of the source material.

These are contextual depth derivatives, not soundings. Vertical references differ between sources and some are unspecified. **Not for navigation.**

## Japan

The 23 December catalogue has 908 tiles, 31 geography archives (89,062,292 bytes) and 719 depth archives (12,810,856 bytes). We downloaded all 750 archives and matched each length and SHA-256.

* Tile IDs are unchanged. Depth references rose from 129 to 719 tiles.
* Charted features rose from 617,324 to 652,144 with upstream PR 78. That rebuild changed no source, licence, datum or depth reference.
* The catalogue lists 22 depth sources, 18 of them new, and every listed source is used by at least one tile: GEBCO 2026, 17 NIED grids and four GMRT windows. One of the 19 new registry entries for Japan, `gttm-hokkaido-north-2020`, is not used.
* Attribution, basemap and broad surface records are identical to the previous reviewed snapshot.
* Japan v6 SHA-256 on 23 December: `a1b51d4816ddd6c36b0ec4ea4adef273071ca7021c9e42f514c9fb064c6b5baa`
* Upstream rebuilt this catalogue on 24 December from OpenStreetMap extracts dated 22 December. 57 of 908 tiles have new content. Tile IDs, the depth source list, every tile's depth record, attribution, basemap and broad surface records are identical. The geography archives matched their lengths and SHA-256.
* Japan v6 SHA-256 on 24 December until 22:50 UTC: `66986e65d07e60a18d5a75bb80d4f226f9951765aef1f64bba2cc1ad227fe773`
* Upstream rebuilt the tiles later that day to keep contour levels when a finer chart takes over ([upstream PR 84](https://github.com/bareboat-necessities/osm-chart-tiles/pull/84)) and to draw doubled lighthouses once ([upstream PR 85](https://github.com/bareboat-necessities/osm-chart-tiles/pull/85), [PR 86](https://github.com/bareboat-necessities/osm-chart-tiles/pull/86)). Tile IDs, attribution, basemap and broad surface records are identical. All 22 depth sources keep their source, licence, edition, datum and credit fields. The same 719 tiles have depths. Two tiles now also draw on the listed `gttm-daito-2020` grid. We downloaded all 750 archives (89,068,462 bytes of geography and 13,247,656 bytes of depths) and matched each length and SHA-256.
* Japan v6 SHA-256 since 24 December 22:50 UTC: `cca34205382fddef80ba24c7930f18d4bb5a66c50e67fcce270bda51614afbce`
* The first OSEA 7 catalogue has the same 908 tile IDs, 22 depth sources and 719 tiles with depths. We downloaded all 49 archives (72,392,171 bytes) and matched each length and SHA-256. Every depth source keeps its source, licence, edition, datum and credit fields. Attribution, basemap and broad surface records are identical. The map extracts are dated 23 December. New object types come from the same OpenStreetMap inputs under the ODbL ([upstream PR 87](https://github.com/bareboat-necessities/osm-chart-tiles/pull/87)).
* Japan v7 SHA-256 of `charts.json.zst` on 25 December until 20:39 UTC: `9f5848cc63e4b7d62f6360f91f695baba99cf316b20207834abf198de5d36aec`
* Upstream then rebuilt the tiles with a faster build ([upstream PR 98](https://github.com/bareboat-necessities/osm-chart-tiles/pull/98)). The lists of tiles, archives and depth sources are identical. Only the catalogue's generation and its source digest differ, so no archive changed.
* The Japan catalogue published on 25 December at 20:39 UTC had SHA-256 `1cfee870040d0f58b7533baaeb3fc2b3d914ac6549df0e2d716b8695b51097e6`.
* The [28 December validation](https://github.com/bareboat-necessities/osm-chart-tiles/actions/runs/52344733302) uses OpenStreetMap extracts dated 26 December. Compared with [25 December](https://github.com/bareboat-necessities/osm-chart-tiles/actions/runs/51842874397), the bathymetry report is identical across all bands. It lists 17 NIED grids, four GMRT windows and GEBCO 2026. The [upstream changes](https://github.com/bareboat-necessities/osm-chart-tiles/compare/897ca4e17254ad92e533308309adedf791670e6c...9c87d27993498ce15db7a8c8ac28c7989c636d44) preserve the depth source registry and notices. All 725 expected detail cells are present. There are 330 source ingestion rejections, up from 329, and zero missing references or geometry conflicts.
* The current Japan `charts.json.zst` has SHA-256 `39f4f16eb366892fd2b618ae5a870d599543d8e0624e40c45a2a2382299cb929`.

## Australia

The 23 December catalogue has 2,017 tiles, 76 geography archives (83,916,391 bytes) and 1,320 depth archives (27,697,922 bytes). We downloaded all 1,396 archives and matched each length and SHA-256.

* Tile IDs are unchanged. Depth references rose from 414 to 1,320 tiles, and none was lost.
* The catalogue lists 80 depth sources, and every one is used by at least one tile. The 78 new ones match the reviewed registry entries in source, licence, edition, datum, checksum and URL. The other two are the Geoscience Australia 2026 and Perth models reviewed earlier.
* GEBCO 2026 no longer supplies any depth tile here. The 3D packs still use it for relief.
* Eight of the 86 new registry entries are not used: three AHO reference sites, three IMAS windows and two GMRT windows.
* Attribution, basemap and broad surface records are identical to the previous reviewed snapshot.
* Australia v6 SHA-256 on 23 December: `37f41a1b52fbecfe53750e908d4997ca5ff19ef22fff47a8fb52c21bd669ba1c`
* Upstream rebuilt this catalogue on 24 December from OpenStreetMap extracts dated 22 December. 64 of 2,017 tiles have new content. Tile IDs, the depth source list, every tile's depth record, attribution, basemap and broad surface records are identical. The geography archives matched their lengths and SHA-256.
* Australia v6 SHA-256 on 24 December until 22:50 UTC: `ff365ff22e72204b8b360dd40c0c1f78005e76dd9136a85a54f759c5e187549a`
* Upstream rebuilt the tiles later that day to keep contour levels when a finer chart takes over ([upstream PR 84](https://github.com/bareboat-necessities/osm-chart-tiles/pull/84)) and to draw doubled lighthouses once ([upstream PR 85](https://github.com/bareboat-necessities/osm-chart-tiles/pull/85), [PR 86](https://github.com/bareboat-necessities/osm-chart-tiles/pull/86)). Tile IDs, attribution, basemap and broad surface records are identical. All 80 depth sources keep their source, licence, edition, datum and credit fields. No tile lost its depths, and 162 more tiles have some, 1,482 in total. All use listed sources. We downloaded all 1,558 archives (83,923,656 bytes of geography and 30,011,557 bytes of depths) and matched each length and SHA-256.
* Australia v6 SHA-256 since 24 December 22:50 UTC: `5eaa218caa1bfeaaa2d797cb3f9903fb6d67561ccff73803ae5755051366c89a`
* The first OSEA 7 catalogue has the same 2,017 tile IDs, 80 depth sources and 1,482 tiles with depths. We downloaded all 129 archives (82,813,383 bytes) and matched each length and SHA-256. Every depth source keeps its source, licence, edition, datum and credit fields. Attribution, basemap and broad surface records are identical. The map extracts are dated 23 December. New object types come from the same OpenStreetMap inputs under the ODbL ([upstream PR 87](https://github.com/bareboat-necessities/osm-chart-tiles/pull/87)).
* Australia v7 SHA-256 of `charts.json.zst` on 25 December until 20:49 UTC: `3ef62d0f346866b576717f5fe965c6cc9f68a632f85c266b85846d7bd46761bc`
* Upstream then rebuilt the tiles with a faster build ([upstream PR 98](https://github.com/bareboat-necessities/osm-chart-tiles/pull/98)). The lists of tiles, archives and depth sources are identical. Only the catalogue's generation and its source digest differ, so no archive changed.
* Australia v7 SHA-256 of `charts.json.zst` since 25 December 20:49 UTC, now bound: `ebfdf300d9092868b4016ff88fe6341cb550fb1b4e8d20c22b530a83ca49671b`

## Europe

The 23 December catalogue has 10,245 tiles, 108 geography archives (884,758,426 bytes) and 1,973 depth archives (64,510,108 bytes). We downloaded all 2,081 archives and matched each length and SHA-256.

* Tile IDs are unchanged. Depth references rose from 1,085 to 1,973 tiles, and none was lost.
* The catalogue lists 81 depth sources, and every one is used by at least one tile. The 46 new ones match the reviewed registry entries in source, licence, edition, datum, checksum and URL. The 35 earlier ones keep their source and licence fields.
* The four BAW grids (`de-baw-trave-2023` and the three TrilaWatt grids) are not in this catalogue. Their server was unreachable, so [upstream PR 81](https://github.com/bareboat-necessities/osm-chart-tiles/pull/81) leaves them out for now. Their licences are reviewed above, but a catalogue that includes them needs a new binding.
* Territorial seas, other maritime limits, military areas and more coastal objects come from the same OpenStreetMap inputs under the ODbL ([upstream PR 78](https://github.com/bareboat-necessities/osm-chart-tiles/pull/78)).
* Attribution, basemap and broad surface records are identical to the previous reviewed snapshot.
* Europe v6 SHA-256 on 23 December: `226c3ddf3f0a015b3aee6d0ce0f6c5bc5640827874a57e3ae090e69e8fc04bba`
* Upstream rebuilt the depth archives on 24 December to keep contour levels when a finer chart takes over ([upstream PR 84](https://github.com/bareboat-necessities/osm-chart-tiles/pull/84)). The chart archives, tile IDs, attribution, basemap, broad surface and coverage records are identical. All 81 depth sources keep their source, licence, edition, datum and credit fields. Only their contour level lists and processing digests differ. No tile lost its depths, and 173 more tiles have some, 2,146 in total.
* We downloaded all 2,254 archives of this version (884,758,426 bytes of geography and 68,313,571 bytes of depths) and matched each length and SHA-256.
* Europe v6 SHA-256 on 24 December until 25 December 00:07 UTC: `a421ebebc58fc131f384411bd735ff7ec3cfa39fdffd23ad49316b5313e0f20d`
* Upstream then rebuilt Europe from newer OpenStreetMap extracts and draws doubled lighthouses once. An incomplete catalogue, `3ed3063fea63d00029649c73fc60247c175daaea964cc5308d719609e8a6a3d8`, was public until 02:17 UTC and is not bound. The complete one has the same 10,245 tile IDs, depth sources, basemap and broad surface records. We downloaded all 2,254 archives (884,854,082 bytes of geography and 68,313,571 bytes of depths) and matched each length and SHA-256.
* Europe v6 SHA-256 since 25 December 02:17 UTC: `ffd0c7f5ef7efdee1c501836795ee35771252deb6d7a0d27db0e3e2fe0784260`
* The first OSEA 7 catalogue has the same 10,245 tile IDs, 81 depth sources and 2,146 tiles with depths. We downloaded all 158 archives (638,744,107 bytes) and matched each length and SHA-256. Every depth source keeps its source, licence, edition, datum and credit fields. Attribution, basemap and broad surface records are identical. The map extracts are dated 23 December. New object types come from the same OpenStreetMap inputs under the ODbL ([upstream PR 87](https://github.com/bareboat-necessities/osm-chart-tiles/pull/87)).
* Europe v7 SHA-256 of `charts.json.zst` since 25 December 19:41 UTC, now bound: `fd2f3316289b453532aa65950899e04eba63df82e77f4b01a5df5da85b0a9490`
