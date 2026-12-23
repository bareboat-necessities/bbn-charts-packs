# OSEA depth sources added on 23 December 2026

**Work in progress.** Japan is complete. The Australian and European catalogues are still being rebuilt upstream, so their digests and source lists are not recorded here yet and no pack is approved from this page.

[Upstream PR 76](https://github.com/bareboat-necessities/osm-chart-tiles/pull/76) adds 155 bathymetry registry entries: 86 for Australia, 50 for Europe and 19 for Japan. The 40 earlier entries keep their source and licence fields. All three regional catalogues are rebuilt from that revision, `05b6af4`.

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

The new catalogue has 908 tiles, 31 geography archives (85,588,216 bytes) and 719 depth archives (12,810,856 bytes). We downloaded all 750 archives and matched each length and SHA-256.

* Tile IDs are unchanged. Depth references rose from 129 to 719 tiles.
* The catalogue lists 22 depth sources, 18 of them new, and every listed source is used by at least one tile: GEBCO 2026, 17 NIED grids and four GMRT windows. One of the 19 new registry entries for Japan, `gttm-hokkaido-north-2020`, is not used.
* Attribution, basemap and broad surface records are identical to the previous reviewed snapshot.
* Japan v6 SHA-256 `3b02a61bf8b4b7873731b4801821fa662406cc082fecb9afcf600f8f9a4e83f4`

## Europe

The public catalogue has 10,245 tiles, 108 geography archives (884,758,426 bytes) and 1,973 depth archives (64,510,108 bytes). We downloaded all 2,081 archives and matched each length and SHA-256.

* Tile IDs are unchanged. Depth references rose from 1,085 to 1,973 tiles, and none was lost.
* The catalogue lists 81 depth sources, and every one is used by at least one tile. The 46 new ones match the reviewed registry entries in source, licence, edition, datum, checksum and URL. The 35 earlier ones keep their source and licence fields.
* The four BAW grids (`de-baw-trave-2023` and the three TrilaWatt grids) are not in this catalogue. Their server was unreachable, so [upstream PR 81](https://github.com/bareboat-necessities/osm-chart-tiles/pull/81) leaves them out for now. Their licences are reviewed above, but a catalogue that includes them needs a new binding.
* Territorial seas, other maritime limits, military areas and more coastal objects come from the same OpenStreetMap inputs under the ODbL ([upstream PR 78](https://github.com/bareboat-necessities/osm-chart-tiles/pull/78)).
* Attribution, basemap and broad surface records are identical to the previous reviewed snapshot.
* Europe v6 SHA-256 `226c3ddf3f0a015b3aee6d0ce0f6c5bc5640827874a57e3ae090e69e8fc04bba`
