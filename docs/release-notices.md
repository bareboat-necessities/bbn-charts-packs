# BBN chart pack notices

**This product is not to be used for navigation.**

BBN distributes these unofficial prepared packs free of charge for evaluation. Charts, terrain, tides and currents may be incomplete or outdated. Do not use them to determine safe passage or under-keel clearance. Consult current official charts, corrections, local warnings and publications for safety at sea. No source agency endorses BBN. This distribution does not satisfy federal chart carriage requirements.

## Source attribution and terms

The matching release manifest identifies the exact sources, transformations, revision, attribution, datum and validity. Keep the applicable notices and licences with any redistributed copies. The complete layer-specific notices are maintained in the [LICENSES directory](../LICENSES):

- [Source credits and general restrictions](../LICENSES/credits.md).
- [OSEA depth sources and notices](../LICENSES/OSEA-NOTICES.md).
- [Terrain source attribution and disclaimers](../LICENSES/TERRAIN.md).
- [Source review and redistribution conditions](redistribution.md), including restrictions on virtual raster acquisitions.

Where applicable, © [OpenStreetMap contributors](https://www.openstreetmap.org/copyright), including OpenSeaMap. The adapted OSM databases are available under [ODbL 1.0](https://opendatacommons.org/licenses/odbl/1-0/). Preserve visible map credit and the accompanying adapted databases. Terrain may include the [GEBCO_2026 Grid](https://doi.org/10.5285/4f68d5c7-45eb-f999-e063-7086abc036fa), GEBCO Bathymetric Compilation Group 2026. Interpolated grid values are not surveyed soundings. Virtual Brazil and Peru raster manifests contain no chart images and confer no rights to those images.

## Regional terrain

BBN clips, reprojects and blends elevation grids to generate terrain tiles. The manifest identifies the sources used in each region. When a region includes the corresponding [Copernicus DEM products](https://dataspace.copernicus.eu/sites/default/files/media/files/2025-06/copernicus_contributing_mission_data_access_v2_cop_dem_licenses.pdf), retain the following credits and warnings with the adapted data.

- GLO-30 — produced using Copernicus WorldDEM-30 © DLR e.V. 2010-2014 and © Airbus Defence and Space GmbH 2014-2018 provided under COPERNICUS by the European Union and ESA; all rights reserved.
- GLO-90 — produced using Copernicus WorldDEM™-90 © DLR e.V. 2010-2014 and © Airbus Defence and Space GmbH 2014-2018 provided under COPERNICUS by the European Union and ESA; all rights reserved.

> The organisations in charge of the Copernicus programme by law or by delegation do not incur any liability for any use of the Copernicus WorldDEM-30.

> The organisations in charge of the Copernicus programme by law or by delegation do not incur any liability for any use of the Copernicus WorldDEM™-90.

## NOAA ENC access conditions

BBN's prepared volumes are transport containers. Before extracting or accessing any modified [NOAA ENC](https://charts.noaa.gov/ENCs/ENCs.shtml) content, including outside BBN, read and accept the full [NOAA User Agreement](https://charts.noaa.gov/ENCs/Agreement.shtml). The [reviewed agreement text](../LICENSES/NOAA-ENC.txt) is available here in the repository.

Chartplotter displays the agreement and requires affirmative acceptance before downloading or installing NOAA-containing volumes. Downloading a container does not constitute acceptance on behalf of another recipient. Preserve NOAA origin, terms and BBN modification notices with every copy. Do not access or redistribute the chart data without satisfying these conditions. Check the manifest because regional terrain and neighboring chart selections can also contain NOAA data.

## Tides and currents

The harmonic pack uses NOAA CO-OPS harmonics adapted by David Flater for XTide (free 20251228 edition). BBN converts these records to SI and SQLite. A compatible Chartplotter reader calculates predictions on demand. No precomputed predictions or Canadian IWLS data are included in this harmonic pack. See the [harmonic source and conversion records](results/harmonics-967.md) and XTide.txt included with the pack. Check station datums, supported years and available corrections. Do not use predictions for navigation or safety at sea.

For any separately reviewed Canadian IWLS derivative, the organization licensee is **Bareboat Necessities**. No commercial use, sale, profit or navigation. Canadian Hydrographic Service data remain subject to Crown copyright. No government endorsement is implied. Preserve the complete [Canadian product notice](CHS-NOTICE.txt) and consult the [Canadian water level conditions](redistribution.md#canadian-water-levels). This conditional notice does not imply that such derivatives are included in the harmonic pack.
