# Universal readers and virtual raster instructions, December 22, 2026

[Chartplotter 66ebf8f](https://github.com/bareboat-necessities/bbn-chartplotter/commit/66ebf8f9d1b543fbd704db4a129f5af23f0e351a) passed [universal reader validation](https://github.com/bareboat-necessities/bbn-chartplotter/actions/runs/51005144631). The Linux amd64 job generated one reference archive. All four readers consumed the same SHA-256 `6959cb1c03328ef7298abef45917575071a1e973a6ff0655598be15845765bf2`. The manifest list hash was `5803755f1e4362af2d470a034d03d96e4550b573fdfd2794e5e25f64dcad4980`. Independent verification checked all four manifests and all 20 volumes. The native jobs also exercised catalogue discovery, range recovery, checksum retry, offline verification and removal. These were synthetic reference packs on hosted runners.

## Virtual packs

This separate Linux amd64 test used the [Trixie amd64 reader from PR 233](https://github.com/bareboat-necessities/bbn-chartplotter/actions/runs/51005144607/job/157467430893), build 944, and the native generator at [1e332dd](https://github.com/bareboat-necessities/bbn-charts-packs/commit/1e332dde008413c792b1b7d2a148ef93e4e7e11c). The test environment supplied its local TLS trust bundle to libcurl. Download and install times include direct provider acquisition. The installed size includes the registry. Each installation was moved to a Unicode path, verified offline and removed.

| Instructions | Indexed sheets | Footprints | Installed bytes | Download and install s | Offline verify s |
| --- | ---: | ---: | ---: | ---: | ---: |
| brazil-raster | 550 | 616 | 537230080 | 43.028 | 0.647 |
| peru-raster | 104 | 104 | 319528173 | 43.366 | 0.201 |

Both manifests specify zero files, zero payload bytes, zero volumes, redistribution disabled and only the built-in operation matching the provider. The review covers BBN acquisition instructions only. No raster or derived chart payload is authorized. Preserve the source notices and restrictions from [Brazil DHN/CHM](https://www.marinha.mil.br/chm/dados-do-segnav/cartas-raster), [Peru DHN](https://www.dhn.mil.pe/portal/cartas-raster) and [SEHINAV](https://www.dhn.mil.pe/sehinav/index.php?seccion=carta_raster). Continue to require the exact provider fingerprints and the pull request workflow's own round trip.

| Instructions | Input SHA-256 |
| --- | --- |
| brazil-raster | `7ca8f27d242940961f526cc9388a82c659fc3bf17dd70bb573104c118c922dce` |
| peru-raster | `b051a9e53f0a3017a1dc96903b02d8a5a2f3278a59481233a26245ae0ebdb6b6` |

The second local test initially pointed verification at an old, empty registry because the move reused a destination directory. Moving the nested installation to a fresh directory and using its registry yielded the offline results above without downloading or preparing the charts again.

## Regenerated instructions after the hydro inventory changes

The generator input includes the C++ support code. Rebuilt both virtual manifests with the same reader after changing the hydro audit. Canonical JSON matched the preceding review after excluding only the revision, generation time and input digest. Both instructions still have zero files, zero installed payload bytes, no volumes, redistribution disabled and a single built-in operation equal to their pack ID. Both direct downloads passed installation, relocation to a fresh Unicode directory, offline verification and independent removal.

| Provider | Direct acquisition and install s | Verify s | Local bytes with registry | Updated input SHA-256 |
| --- | ---: | ---: | ---: | --- |
| Brazil | 42.438 | 0.523 | 537230073 | `e8269406609cc6c300f9d5de34c5c838a30378ccdc9ddb122784c52d3c2e1359` |
| Peru | 36.214 | 0.205 | 319527893 | `521d041c8a8955a3d77cdde8c2dcb13b98b233edb2f261c726ce7678596143fa` |
