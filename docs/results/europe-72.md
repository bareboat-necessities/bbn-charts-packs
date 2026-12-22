# European OSEA update with Dutch depth grids

The [22 December 2026 upstream run](https://github.com/bareboat-necessities/osm-chart-tiles/actions/runs/51091039470) published the [Europe v6 catalogue](https://github.com/bareboat-necessities/osm-chart-tiles/releases/download/tiles-europe-catalog-v6/catalog.json) with SHA-256 `6904a7b805b6f00f3820a2458589da063dff44c87d88f242290a98558cb7fdc2`. The [archive and mask report](europe-72.json) records this exact snapshot.

## Source and coverage checks

The 105 geography archives (810,788,335 bytes) match the [preceding catalogue](europe-74.md). All 10,245 stored tile records retained the same geography. The C++ reader expands the shared detailed geography to include all 9,038 Harbor IDs. The native planner accounted for all 19,283 IDs in seven masks with 20,103 references. The 30 existing source entries retained their metadata and source digests after excluding the processing hash from comparison. The [five new grids](dutch-rws-72.md) matched the reviewed registry, including hash domains, datums, survey details, changes and terms.

Every previous depth-bearing tile retained depth. Of the 1,075 existing attachments, 1,072 changed. Ten additional Dutch attachments use 411,599 bytes, with one carrying both NAP and LAT sources. The 1,085 depth files total 29,691,179 bytes. The compatible C++ reader passed modeled-depth verification. The earlier build 963 cannot read this registry.

All 1,190 archive URLs, sizes and digests matched GitHub's uploaded asset records across 24 public upstream prerelease tags. We rehashed the files locally against the catalogue, including cached files. These are OSEA source artifacts. The seven BBN vector packs and their terrain still require compatible generation, offline installations, coverage, portrayal and size checks. All earlier European sizing reports describe older inputs.

## Use and attribution

Retain the [Dutch attribution and change notices](../../LICENSES/OSEA-NOTICES.md#dutch-channel-grids) and [previous European conditions](europe-74.md). Preserve source-specific NAP and LAT datums and partial survey warnings. Use modeled geometry only for contextual display. **Not for navigation or safety at sea.** This review does not cover new editions or unlisted Dutch products.
