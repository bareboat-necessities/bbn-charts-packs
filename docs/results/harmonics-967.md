# Harmonic data release check, 22 December 2026

The only approved input for this pack is the [20251228 free TCD archive](https://flaterco.com/files/xtide/harmonics-dwf-20251228-free.tar.xz). Its COPYING identifies NOAA CO-OPS/NOS as the original source and David Flater as the adapter. Each of the 8,064 records carries the NOS identifier context and Public domain restriction. Preserve COPYING as LICENSES/XTide.txt. BBN converts feet and knots to SI and indexes the records in SQLite. The result is modified, unofficial, for evaluation only and not for navigation. No other XTide databases or Canadian IWLS predictions are included.

| Input | SHA-256 |
| --- | --- |
| Archive | 7639d4bb8311a66d75e1de45c69c908c46b26b24c6a305c0050b6cc16933f980 |
| TCD | 33f97cb73ac25a0fec273950c0b85ff55ddbe7edf4448e80ea8d5b3d59b0aeb1 |
| COPYING | 25bc11c5e5415b75e169e0d7edfbf6353911a40b27ab3ec0898ca17361e5b6a2 |

Linux amd64 local trial with build 967 for transport and [Chartplotter #240](https://github.com/bareboat-necessities/bbn-chartplotter/pull/240) for calculation. The complete acquisition, conversion, compression, installation, relocation and verification took 6.86 seconds. The archive produced 1,732,732 compressed and 7,944,216 installed bytes. The converter preserves omitted slack offsets as SQL NULL for 6,141 records. All 1,923 subordinate current records have both offsets, including explicit zero corrections. The database has 101,539 nonzero constituent terms, 176 annual corrections per year from 1700 to 2100, 3,349 level records and 4,715 current records including bins. Of those records, 3,979 have subordinate corrections.

The reader evaluated all records for 22 December 2026. It returned 1,242 MLLW level series and 2,174 vector series. Another 4,597 had events only, including 618 reference records without both directions. The reader excluded 51 approximate datum records from MLLW results. Stored annual tables do not guarantee station accuracy over the entire period.

After relocation, offline calls for 1611347 and ACT1616 returned samples and events, and 1613077 and ACT0091 returned corrected events. A separate comparison of 288 UTC ten-minute samples per site against CO-OPS on 22–23 December found maximum absolute differences of 0.008 m at Honolulu 1612340 and 0.0011 kn in speed at Pollock Rip ACT1616 bin 1. These two spot checks do not establish accuracy for other sites, directions or subordinate corrections.
