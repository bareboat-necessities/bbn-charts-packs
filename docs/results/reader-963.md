# Universal reader verification for build 963

On 2026-12-22, [Chartplotter #237](https://github.com/bareboat-necessities/bbn-chartplotter/pull/237) passed [Debian](https://github.com/bareboat-necessities/bbn-chartplotter/actions/runs/51076314585), [Windows](https://github.com/bareboat-necessities/bbn-chartplotter/actions/runs/51076314626), [visual regression](https://github.com/bareboat-necessities/bbn-chartplotter/actions/runs/51076314711) and [shared pack tests](https://github.com/bareboat-necessities/bbn-chartplotter/actions/runs/51076314632).
The generator pin `07e99c68a67a63a5719e44c3d126195007f52336`, the CI merge `772f729bf2c103a0cd1fdf3a7297da223e382e88` and [the main merge](https://github.com/bareboat-necessities/bbn-chartplotter/commit/8b19d564688bbf987a4268cd0f34377bc11117ef) share tree `839ba2c0a4d72b5acbb057229279ce4868b8b4fa`.

The [Linux amd64 producer](https://github.com/bareboat-necessities/bbn-chartplotter/actions/runs/51076314632/job/157709565803) built one reference ZIP. We checked each hosted job's ZIP and manifest-list SHA-256 against the downloaded artifact and rehashed each of its 20 volumes. No reader generated its own input.

| Hosted reader | Result |
| --- | --- |
| [linux-amd64](https://github.com/bareboat-necessities/bbn-chartplotter/actions/runs/51076314632/job/157714215451) | Passed |
| [linux-arm64](https://github.com/bareboat-necessities/bbn-chartplotter/actions/runs/51076314632/job/157714215438) | Passed |
| [windows-amd64](https://github.com/bareboat-necessities/bbn-chartplotter/actions/runs/51076314632/job/157714215728) | Passed |
| [windows-arm64](https://github.com/bareboat-necessities/bbn-chartplotter/actions/runs/51076314632/job/157714215617) | Passed |

| Input | SHA-256 |
| --- | --- |
| Reference ZIP | `647ee458760949cf8c4343583fde26af69556af507f15138853164ec7b0a73dd` |
| manifests.sha256 | `251b01574dc5b2c6e868c0de73893026e4fc8f5502e1a0ff3faa8d42709f25a4` |
| [Trixie amd64 artifact ZIP](https://github.com/bareboat-necessities/bbn-chartplotter/actions/runs/51076314585/job/157709561440) | `57410ccbff041a6b2a353a66a85c9ff9c99f87b61099a0e213ec844971c0e1a3` |
| Extracted usr/bin/chartplotter | `b5636965448ca8f44a45cf402c4e1c911c6c193f549caf25acf3cd2bc67d9d77` |

| Reference fixture | Volumes | Compressed bytes | Installed bytes |
| --- | ---: | ---: | ---: |
| noaa-east | 7 | 54,396 | 1,340,535 |
| noaa-east-3d | 1 | 3,826 | 45,080 |
| world-shapes | 4 | 29,238 | 221,184 |
| tides-currents | 8 | 64,455 | 663,088 |

The tests exercise four-shard queries, 127 vector meshes, terrain, Low through Full basemap levels and synthetic 90-day hydro data including two current bins. They also exercise catalogue-only NOAA and OSEA region IDs and paired terrain, rejection of mismatched pairs, interruption recovery, corrupt inputs, offline use and removal. These fixtures measure format compatibility. Production data still require full regional and source checks. The arm64 jobs ran on hosted machines.

A separate Linux amd64 trial used the extracted Debian package. A clean offline vector install stopped before activation when the IHO S-101 catalogue was missing. With the NOAA agreement accepted and the independently obtained `Signed101_PC_2.1.0.zip` (SHA-256 `33cd0ac8bb883eb4484ab8c7e538f6701247e28ce02abd45326d50412bbbce6c`) beside the USB manifests, all four installed and verified after moving the registry and data to a Unicode path. The reference pack does not redistribute the portrayal catalogue.

The native notice generator reproduced the [CHS clause 10](https://www.tides.gc.ca/en/licence-agreement) template after inserting Bareboat Necessities. The [complete notice](../CHS-NOTICE.txt) SHA-256 is `909a9631b21f7f83c4472acdedb84a415815daa47d57b3bf33357df656e684a2`. This check covers the notice for non-commercial evaluation with no navigation use. It does not validate a live forecast snapshot.
