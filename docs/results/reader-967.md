# Build 967 universal pack reader validation

[PR #238](https://github.com/bareboat-necessities/bbn-chartplotter/pull/238) merged on December 22, 2026. The tested head `c0145c6797b38a598570e612bae721e6ee283570`, test merge `5fbe051808c422312cafd90600bc9c5eb05b84e1` and [main merge](https://github.com/bareboat-necessities/bbn-chartplotter/commit/0e31a6c1ea171e70db497395e9023e291c915763) share tree `3cf1f0fa8f1ac4d54f0566c56a1c10f2b5db8b9c`. The review correction keeps the prior NOAA event denial inventory until the successful completion of both station passes and a single SQLite transaction. Local tests reproduced all seven reference products, including the four current series with 2,722 events, after the change.

## Same bytes on four hosted readers

The [Linux amd64 producer](https://github.com/bareboat-necessities/bbn-chartplotter/actions/runs/51095497742/job/157776439877) generated the ZIP once. Each consumer log showed the same artifact and manifest-list SHA-256, the Dutch source check with both NAP and LAT, 127 vector meshes, geographic queries across four shards, terrain, all four basemap levels and 90 days of hydrographic fixtures. The suite also tests discovery and selection of catalogue-only NOAA and OSEA region IDs with their matching relief. All runs used hosted machines.

| Hosted reader | Result |
| --- | --- |
| [Linux arm64](https://github.com/bareboat-necessities/bbn-chartplotter/actions/runs/51095497742/job/157781098015) | Passed |
| [Linux amd64](https://github.com/bareboat-necessities/bbn-chartplotter/actions/runs/51095497742/job/157781098892) | Passed |
| [Windows amd64](https://github.com/bareboat-necessities/bbn-chartplotter/actions/runs/51095497742/job/157781098205) | Passed |
| [Windows arm64](https://github.com/bareboat-necessities/bbn-chartplotter/actions/runs/51095497742/job/157781098023) | Passed |

| Input | SHA-256 |
| --- | --- |
| Reference ZIP | `d45eded31abaefb85298b865f571781d61418e53fb1b39bed7eed4a5cdcebaaf` |
| manifests.sha256 | `d106aec1bc80bff31d97213d56ca8c7b73cc7e15ae2034fb4f32b0b844580826` |
| [Trixie amd64 ZIP](https://github.com/bareboat-necessities/bbn-chartplotter/actions/runs/51095497749/job/157776437168) | `73dfd6e04c8a08535135f02fca3d2076290b4b36617f7931fafb255a8a531543` |
| Extracted usr/bin/chartplotter | `d11171e41b494ca4123a5a40268453f050665bbe3bfb1f52607d0121566bc17b` |

Independently rehashed the four reference manifests, their 20 volumes, the OSEA catalogue and its synthetic Dutch depth attachment. The Linux reader reopened the reference data locally. The Dutch test exercises all five registered source identities. The separate [source snapshot review](europe-72.md) covers the actual European upstream archives.

## Additional local Linux amd64 tests

Build 967 passed native installation, recovery and rollback. A fresh 90-day live pilot acquired two NOAA tide stations, two NOAA current bins and two CHS stations in 31.81 seconds. The 27 intentionally small volumes totalled 220,419 bytes, installing 905,001 bytes in 0.147 seconds. Four offline queries completed in 65 ms.

The [combined diagnostic](iwls-03075.md) also passed with build 967. It retained all 9,039 station and bin records, 314 confirmed full denials and three reference stations with samples but no extrema. The native checks decoded 4,105,741 events with zero continuity rejections. Installation took 8.37 seconds, relocation, cleanup and verification 5.18 seconds and the four offline queries 80 ms total. Local snapshot assembly and hosted reader fixtures do not establish release readiness for the complete forecast. Require a fresh CI export and review.
