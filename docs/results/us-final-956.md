# Verify NOAA East and North and audit the 17 installed vector regions

On December 22, 2026 the [native pack writer](https://github.com/bareboat-necessities/bbn-charts-packs/tree/7113b6d5d6e9ef1a5a72fc9b25320afce4a70ded) ran on local Linux amd64 with [Chartplotter build 956](pacific-956.md). These are local round trips on RAM-backed storage. No physical Raspberry Pi measurements or public release assets are represented here.

| Pack | Chart IDs | Features | Compressed bytes | Installed bytes | Download s | Cold s | Warm s | Compression s | Install s | Verify s | Install peak KiB |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| noaa-east | 2,601 | 1,428,618 | 2,370,459,770 | 3,585,295,916 | 44.02 | 155.05 | 0.88 | 35.04 | 22.79 | 13.32 | 144,120 |
| noaa-north | 1,193 | 922,452 | 1,742,193,429 | 2,467,695,363 | 48.03 | 99.03 | 0.50 | 20.36 | 15.06 | 8.61 | 122,076 |

Download time covers acquisition and source checks. Cold and warm times include the full preparation command. Wait4 peak RSS can include the generator's pre-exec memory. It does not isolate installer allocations.

## NOAA collection review

The consolidated [NOAA exchange set](https://charts.noaa.gov/ENCs/ENCs.shtml) covered all 7,114 eligible cells across six usage bands. The active catalogue and footprint XML matched both before and after acquisition. Their SHA-256 digests were `b415f3a9b067e3df6b4790b105829b4b28aefaaeb731932401c8e0d98dd0fb22` and `9169c111a16bd0219dc2414a193280cec0bc4f10f6f01d459822ce9d9e3913b8` respectively. The national exchange agreement matched `27b503af0727216809c8cc9cd73a8895073f43535f4e1bdba8b0b14c599f848f`. The reader displayed the [reviewed text](../../LICENSES/NOAA-ENC.txt) when installing. Without acceptance, the offline CLI exited with status 3 and requested explicit agreement before reading the volume. The publisher trial installed with explicit assent. This review is at the collection level.

Keep the [complete NOAA agreement](https://charts.noaa.gov/ENCs/Agreement.shtml), official source link, BBN modifications and unofficial chart warning visible. The [public container conditions](../december-source-review.md#noaa-enc) apply. Each recipient must independently accept before chart access. The publisher's assent cannot cover anyone else.

## Offline validation

The [measured inputs and coverage](./us-final-956.json) record the exact generation keys and volumes. For each region the prepared and installed inventories matched. All volume and notice digests passed. The warm profiles reported zero mesh and decode calls. In [all 20 image pairs](us-final-956-visual.json) the locally prepared PNG matched the default offline installation with software Vulkan, terrain and basemap disabled. These checks apply to the listed regions only.

## NOAA and full vector union

Across all six NOAA regions, the [native installed union audit](us-final-956-coverage.json) found all 7,114 unique NOAA IDs across 7,935 regional references. This includes [West, Gulf and Lakes-Rivers](us-956.md) and [Pacific](coasts-956.md). The six regions totalled 7,597,927,990 compressed bytes, 11,343,380,333 installed bytes and 4,485,273 feature records including shared coverage. The publication inventory accepted the matching revisions of shared charts and rejected an isolated negative test that gave US1GLBDD a different fingerprint in one region.

East used the same native writer at level 9 with nine volumes capped at 256 MiB. A local test harness released consumed scratch files during packaging and installation. Compression time includes a separate SHA-256 pass over the volumes. After installation and verification, the software Vulkan process exited during the rotated New York comparison. A fresh trial recorded exit 137 at that view. We kept the second installed payload, resumed with one llvmpipe thread and finished the last three Chesapeake views in separate processes. All 15 PNG pairs matched byte for byte and no preparation was reported. The table records the second trial. Peak child RSS exceeded 128 MiB and includes the parent process before exec. These timings are specific to this workspace.

The audit across all 17 installed vector regions found 31,610 unique IDs across 33,321 references and 13,733,757 feature records, including overlaps. Sizes totalled 20,601,502,533 compressed and 29,187,939,612 installed bytes. All 130 PNG pairs matched. The [European component](europe-956.md) used catalogue `0c4ffdc7`. [Upstream run 51061193546](https://github.com/bareboat-necessities/osm-chart-tiles/actions/runs/51061193546) replaced it during testing. These results do not validate the new European inventory, its depth sources or the new compressed sizes.
