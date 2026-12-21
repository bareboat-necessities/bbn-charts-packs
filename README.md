# bbn-charts-packs
Prepared packs for BBN chartplotter 

This project is for creating prepared packs
in BBN chartplotter format via GitHub CI actions. The packs are published in corresponding GitHub releases. 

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

Requirements:
- Keep each compressed downloadable pack under 3GB
- Split provider data into geographical areas
to satisfy the requirement above

Suggested areas:



