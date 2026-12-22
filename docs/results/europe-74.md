# European OSEA catalogue change on 22 December 2026

[Upstream generation](https://github.com/bareboat-necessities/osm-chart-tiles/actions/runs/51061193546) published Europe v6 with SHA-256 `60d05144d4060356c7b2a3503bb94ccaae4b3fad2afa2fcd6d51ee696c54c0b8`. The [build 956 measurements](europe-956.md) apply only to the previous catalogue. Rebuild and check all seven logical sizes against the strict 2,000,000,000 byte limit before promotion.

## Coverage and compatibility

The native planner found 19,283 unique IDs in 20,096 regional references, including 813 shared references. Bands 1 through 5 contain 24, 216, 967, 9,038 and 9,038 IDs respectively.

| Region | References |
|---|---:|
| Britain | 3,762 |
| Finland | 2,984 |
| North Sea | 444 |
| Norway | 3,068 |
| Southeast | 2,497 |
| Southwest | 5,702 |
| Straits | 1,639 |

On Linux amd64 the vendored reader at [454b01e](https://github.com/bareboat-necessities/bbn-chartplotter/commit/454b01e536aefbdb38d4b09fb070f709bac06c19) opened the previous 19,281 cells and rejected the new registry with `unknown hydrographic source`. The [European reader](https://github.com/bareboat-necessities/bbn-chartplotter/pull/227) at `e2caa181207cd9cd817d74d5d02b1da9eae2c017` opened both catalogues and verified the Stavanger cells `b4_47500000_590000000` and `b5_47500000_590000000`. This source-level check covers neither full compilation nor cross-platform installation.

Downloaded all 1,075 distinct depth attachments and verified all 29,279,695 bytes against lengths and SHA-256 digests from the catalogue. The European reader passed its modeled depth checks. Seven attachments carry two sources, giving 1,082 source references. The [input inventory](europe-74.json) includes the source hash domains and processing fingerprints supplied upstream. Null fields denote absent metadata for the two older HE622 products. The 28 additional entries matched [the upstream configuration](https://github.com/bareboat-necessities/osm-chart-tiles/blob/f5f52c369e5ba0500d12aee2628410fe16d801c0/config/bathymetry.json) on source digest, credit, licence, DOI, datum, changes, restrictions and URL. These checks identify the published derivatives. The original surveys were not reprocessed in this test.

## Scope of redistribution review

For free contextual visualization only. **Not for navigation or safety at sea.** Retain [the credits, changes and warnings](../../LICENSES/OSEA-NOTICES.md), licence links, source registry and incomplete survey markings. Keep derived contours and areas separate from measured soundings and safety calculations. Do not infer a common datum across sources.

* [Kartverket terms](https://www.kartverket.no/en/api-and-data/terms-of-use) and the [open service record](https://kartkatalog.geonorge.no/api/getdata/8896c751-f3e0-4e4c-86e2-7579cea1f111) cover nine windows from the free 50 m model under CC BY 4.0. Exclude restricted finer data. The vertical reference remains unverified.
* [Syke terms](https://www.syke.fi/en/environmental-data/use-license-and-responsibilities) and the [named Finnish dataset](https://metatieto.ymparisto.fi/geonetwork/srv/api/records/%7BDC4AD1E9-F4E5-4998-825D-D2CA4836A2F5%7D) cover the 2016 inland contours under CC BY 4.0. Preserve local lake reference uncertainty.
* [Mohrmann and Kampmeier, PANGAEA.938628](https://doi.pangaea.de/10.1594/PANGAEA.938628) covers the Fehmarn grid under CC BY 4.0. Preserve the unverified survey reference. The two HE622 inputs retain their separate reviews.
* [SOCIB v1.0.0](https://api.datacite.org/dois/10.5281/zenodo.20379067) covers the three reviewed Balearic derivatives under CC BY 4.0. Preserve the survey dates, quality masking and local geoid reference.
* [EMODnet product terms](https://erddap.emodnet.eu/erddap/info/bathymetry_dtm_2024/index.html) allow free redistribution of the composite 2024 DTM. Limit use to these 13 LAT windows, preserve interpolation warnings and exclude legal, navigational and safety use. This review grants no rights to separate input surveys.
* [GEBCO terms](https://www.gebco.net/data-products/gridded-bathymetry/terms-of-use) apply to the [2026 grid](https://doi.org/10.5285/4f68d5c7-45eb-f999-e063-7086abc036fa). Identify resampling and the MSL reference and retain the citation and disclaimer. No endorsement is implied.

This source review leaves all new European vector and relief pack approvals pending compatible generation, installation, coverage and size evidence.
