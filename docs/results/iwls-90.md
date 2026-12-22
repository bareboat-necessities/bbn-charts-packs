# Canadian prediction derivative review, December 22, 2026

**This product is not to be used for navigation.** Bareboat Necessities is the organization licensee. Use is limited to free non-commercial evaluation, without sale or profit. Retain the [complete clause 10 notice](../CHS-NOTICE.txt), CHS rights, station datum, validity and quality metadata. No commercial, navigational or raw feed distribution rights are granted. Monitor the [CHS agreement](https://www.tides.gc.ca/en/licence-agreement) for changes and follow its termination conditions.

## Scope

Checked all four notice paragraphs against clause 10 of the CHS agreement. Replacing the user name placeholder with Bareboat Necessities produced the shipped notice. The publisher checks the complete text at the start of the manifest disclosure and includes it on the hydro release page. The generator stores the notice in the hydro directory. These checks apply to the processed station database and binary forecast series only. The source review does not authorize a full pack without a separate check of its exact inputs and installed contents.

| Record | SHA-256 |
| --- | --- |
| [IWLS station inventory](https://api-iwls.dfo-mpo.gc.ca/api/v1/stations?time-series-code=wlp) | `5666b45c42f6219831e081946ba409f518ccf78cc927ca73e3cde59e8acc2857` |
| Normalized clause 10 template | `3fc9ef6804e3bbdce20ce111fa816eab642fff27d2d489ffcf9e00e43b21eca5` |
| Completed notice | `909a9631b21f7f83c4472acdedb84a415815daa47d57b3bf33357df656e684a2` |

## Local Linux amd64 diagnostic

The [Chartplotter exporter](https://github.com/bareboat-necessities/bbn-chartplotter/pull/235) ran with local checkpoints and the workspace TLS trust bundle. A second inventory fetch matched the first digest. Of 1,149 entries, 1,088 offered CHS-SHC WLP. All 1,088 identities survived. For the 90 days from 2026-12-22 00:00 UTC to 2027-03-22 00:00 UTC, 1,060 stations had products. The remaining 28 were inactive with confirmed empty windows and half-windows, including 04380. They remain searchable without synthetic levels. The station product references cover 13,734,340 samples including both endpoints.

There were 1,059 unique files totalling 219,542,064 bytes. Stations 15520 and 15540 shared the same bytes. The 1,058 ten-minute series contained 12,961 samples each. Station 04550 supplied 8,641 values at fifteen-minute intervals. Values are unreviewed quality code 2 in metres relative to the station datum. The diagnostic checked file integrity, finite values, cadence, time span, spatial indexes, unavailable status and the SQLite quick check.

A local pilot combined this Canadian database with two NOAA tide stations and two NOAA current stations. Three volumes at Zstandard level 9 totalled 39,729,059 bytes for 220,364,089 installed bytes. Verification and packaging took 2.198 s. Build 953 installed offline in 0.895 s. Relocation, cleanup and verification took 1.127 s. The measured child peak was 85,036 KiB. Acquisition time is excluded because the station run resumed from checkpoints. The pilot contains only four US stations and cannot be published as the complete pack. These timings are from a Linux amd64 workspace with memory-backed storage.
