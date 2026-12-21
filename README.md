# bbn-charts-packs
Prepared packs for BBN chartplotter 

This project is for creating prepared packs
in BBN chartplotter format via GitHub CI actions. The packs are published in corresponding GitHub releases of this project. 


Supported pack types:

- World shapes
- Relief and bathymetry
- Vector charts (sea, inland)
- Raster charts (sea, inland)
- Relief 3D
- TidesNCurrents
- Climatology 
- Virtual pack (still instructs BBN chartplotter do one time preparation)
- Virtual pack (for online vector tiles providers with local caching. Examples: FreeNauticalCharts, OpenSeaMap-vector-tiles)
- Virtual pack (possibly) for satellite raster overlays
- Virtual pack (possibly) online weather GRIBs
- Virtual pack (possibly) online AIS data


Requirements:

- Keep each compressed downloadable pack under 3GB
- Split provider data into geographical areas
to satisfy the requirement above
- 3D relief packs must follow exactly same geographical coverage of a corresponding chart pack
- 3D relief packs (containing meshes) need to be prepared on a system which has all enc and .osea and relief/bathymetry and full world shapes data installed for best accuracy (for the coverage being prepared)
- Do not lose any coverage areas from original sources
- Automatically updated via periodic (weekly)
GitHub CI actions


Suggested areas:

- NOAA USA East Coast, Lakes and rivers, West Coast + North + Russia part, Pacific and Other World
- Australia: East, West, Surrounding areas
- Europe: Euro North, Euro South West, Euro South East, Africa and MidEast
- Japan stays as one


