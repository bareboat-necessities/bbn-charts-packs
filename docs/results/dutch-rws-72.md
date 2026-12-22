# Dutch elevation source review, 22 December 2026

**Partially surveyed. Not for navigation.** These standalone Rijkswaterstaat grids are not maintained through Notices to Mariners. Exclude them from safety calculations and retain gaps, survey uncertainty and the distinction between NAP and LAT.

## Scope

The [upstream OSEA registry](https://github.com/bareboat-necessities/osm-chart-tiles/blob/e79154bbc15050a55fbafb63170471c0afe44c60/config/bathymetry.json) pins two whole GeoTIFFs and three windows from the [one-metre elevation collection](https://downloads.rijkswaterstaatdata.nl/bodemhoogte_1mtr/). On 22 December each of the five official records below linked its exact TIFF, identified [CC0 1.0](https://creativecommons.org/publicdomain/zero/1.0/) and warned against navigation. This review covers only those editions, including the stated window limits. It does not cover Inland ENCs, other Dutch exchange sets or a replacement at the same URL.

| Official metadata | Datum | Bytes hashed | Input |
| --- | --- | ---: | --- |
| [Amsterdam and North Sea Canal](https://www.nationaalgeoregister.nl/geonetwork/srv/api/records/1986875a-f58b-4511-8323-96881f456673/formatters/xml) | NAP | 78,761,185 | Entire TIFF |
| [IJmuiden approach](https://www.nationaalgeoregister.nl/geonetwork/srv/api/records/48259a21-983e-4f44-9f21-5fb7b89c0ebd/formatters/xml) | LAT | 595,762,228 | Entire TIFF |
| [Vlissingen](https://www.nationaalgeoregister.nl/geonetwork/srv/api/records/54adb0e3-a17f-41fc-b0aa-13df1896bcbc/formatters/xml) | NAP | 58,374,272 | 3872 × 3769 window |
| [Marsdiep](https://www.nationaalgeoregister.nl/geonetwork/srv/api/records/eafd7b8c-a60a-4721-b3c4-df7f37931cf6/formatters/xml) | NAP | 68,590,848 | 4128 × 4154 window |
| [Rotterdam approach](https://www.nationaalgeoregister.nl/geonetwork/srv/api/records/851dcb53-ff98-41cb-ab8d-0433e11f12b2/formatters/xml) | LAT | 86,193,536 | 4862 × 4432 window |

## Checks

The [five grid digests](dutch-rws-72.json) match the source identities in [Chartplotter #229](https://github.com/bareboat-necessities/bbn-chartplotter/pull/229). Each source had a one-metre north-up grid in RD New, EPSG 28992. The original TIFFs were read locally with GDAL. For the three windows, the tuple specifies left easting, top northing, columns and rows. We hashed the native Float32 elevations in row order from north to south, in little-endian form, including NoData. No resizing, reprojection or vertical conversion preceded the hash check. All five SHA-256 digests matched.

OSEA derives contours and depth areas from clipped and resampled elevations, reversing sign in the original datum. The IJmuiden and Amsterdam inputs are separated at 4.53° E. They supply no measured soundings. Retain the [source and change notices](../../LICENSES/OSEA-NOTICES.md#dutch-channel-grids) and non-navigation warning. A matching source grid does not establish the identity or coverage of an OSEA release. Verify the public catalogue and attachments, compatible reader, regional inventories, portrayal and final sizes before approving the generated packs.
