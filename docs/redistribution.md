# Redistribution review, 22 December 2026

The current tides-currents scope is the [reviewed free harmonic archive](results/harmonics-967.md) only. Earlier IWLS and CO-OPS prediction notes below apply to historical diagnostic builds.

The inputs of a particular build determine its release eligibility. Neither an upstream release nor a successful compile grants redistribution rights. Record evidence in a reviewed change to [reviews.json](../reviews.json) before uploading. Code licences and data licences are independent.

| Input | Scope and conditions | Release decision |
| --- | --- | --- |
| [NOAA ENC](https://www.nauticalcharts.noaa.gov/charts/noaa-enc.html), [All_ENCs](https://charts.noaa.gov/ENCs/ENCs.shtml) | Include the official source dates and credits. BBN produces an unofficial display. Check exchange-set notices for third-party material, particularly international coverage. | [15 CFR § 995.1(c)](https://www.law.cornell.edu/cfr/text/15/995.1) distinguishes uncertified distribution from official carriage-compliant distribution. BBN makes no official or carriage claim. Resolve any identified third-party restrictions before publication. |
| [OSEA](https://github.com/bareboat-necessities/osm-chart-tiles/blob/main/OSEA-NOTICES.md), [OpenStreetMap](https://www.openstreetmap.org/copyright), OpenSeaMap and [OSMSHP](https://github.com/chartcatalogs/shapefiles) | The OSM-derived database is offered under [ODbL 1.0](https://opendatacommons.org/licenses/odbl/1-0/). Retain catalogues and [notices](../LICENSES/OSEA-NOTICES.md), visible credit, share-alike and downloadable machine-readable adapted data. Preserve original and derived database access when distributing a rendered work. | The reader shows visible credit. Preserve [ODbL section 4](https://opendatacommons.org/licenses/odbl/1-0/) notices and machine-readable reuse rights for every distributed adaptation, including all four basemap levels from Low through Full. Check any non-OSM components separately. |
| [German grid contours](https://github.com/bareboat-necessities/osm-chart-tiles/blob/main/docs/hydro-rights.md) | PANGAEA.972152 and .972153, Keller et al., CC BY 4.0. Keep attribution, survey date, changes and historical MSL warning. | These layers are distinct from the experimental German points and BSH/FNC local inputs. |
| [Pacific](https://github.com/bareboat-necessities/osm-chart-tiles/pull/70) and [European](https://github.com/bareboat-necessities/osm-chart-tiles/pull/71) depth supplements | Source registries and notices are revision specific. Check each catalogue, vertical datum and model/survey attribution against the actual pinned reader. | Do not infer rights for new grids or surveys from the two German licences. Block until the matching catalogue, consumer and notices have been verified together. |
| [GEBCO 2026 terms](https://www.gebco.net/data-products-gridded-bathymetry-data/gebco2026-grid) | The published grid is public domain. Retain the grid citation and disclaimer, disclose changes, avoid misrepresentation and endorsement. This covers the grid product only. | [Attribution](../LICENSES/credits.md) included. Check each additional grid used by a terrain build. |
| [Other elevation providers](https://github.com/bareboat-necessities/bbn-chartplotter/blob/main/src/relief/relief_providers.cpp) | Inventory the distinct terrain sources and versions. Review BlueTopo, NOAA CRM, ETOPO, USGS, EMODnet, GMRT, NONNA, regional polar and Pacific data, Copernicus, NASADEM, SRTM, ALOS, NZ and Australian grids and [Mapzen composite notices](https://github.com/tilezen/joerd/blob/master/docs/attribution.md) separately. | A permissible GEBCO input does not clear the combined output. Unverified combinations stay unpublished. |
| [NOAA CO-OPS](https://tidesandcurrents.noaa.gov/disclaimers.html) | Public domain unless otherwise annotated. Credit NOAA, retain timestamps, identify changes and avoid official status. | Check annotations and prediction expiry. Exclude live observations. |
| [Canadian inventory](https://open.canada.ca/data/en/dataset/87b08750-4180-4d31-9414-a9470eba9b42), [IWLS agreement](https://www.tides.gc.ca/en/licence-agreement), [XTide](https://flaterco.com/xtide/files.html) | Station inventory uses OGL Canada. The separate CHS agreement limits navigation and commercial derivatives. TCD archives have independent terms. | See [Canadian water levels](#canadian-water-levels). Only CHS-owned IWLS water-level predictions are included alongside NOAA CO-OPS. |
| [IHO S-101 portrayal catalogue](https://github.com/iho-ohi/S-101_Portrayal-Catalogue/tree/05063500e898544c90078ab78a61efc72b7e62f3), symbols, fonts | Record the reference hash. The exporter excludes the portrayal directory, raw symbols, font files, and device-specific caches. | Review rights for any embedded derived representations and ensure offline operation before clearing a revision. |
| [Brazil snapshot](https://github.com/chartcatalogs/br_rnc_archive/releases/tag/2025-11-13), [Peru DHN](https://www.dhn.mil.pe/portal/cartas-raster), [SEHINAV terms](https://www.dhn.mil.pe/sehinav/index.php?seccion=carta_raster) | Original chart rights remain with the providers. | Virtual manifests contain no raster payloads. Source-specific terms apply on direct acquisition. |

## Source decisions for the four-level generator

Use [generator.sha](../generator.sha) to select the matching entry in the [review registry](../reviews.json). Each entry describes a particular generator revision. Source decisions describe permitted uses. A build record additionally binds the exact generator, pack, complete source object, source requirements, input fingerprint and, for relief, the observed terrain source list. A change in any of these needs another review. A pending source blocks distribution even with a matching fingerprint.

See the [December source decisions](december-source-review.md) for the reviewed catalogue fingerprints and exclusions. Each pin needs four native reports from one hosted reference run. Physical Pi 4 and Pi 5 measurements are optional for publication.

### December 22 catalogue transition

Build 956 passed [four hosted native readers](https://github.com/bareboat-necessities/bbn-chartplotter/actions/runs/51049592739). Its [Pacific and virtual trials](results/pacific-956.md), [NOAA results](results/us-final-956.md) and [shoreline checks](results/shoreline-956.md) apply only to those recorded inputs. The [enriched European catalogue](results/europe-74.md) changed after those trials. Its [verified source assets and size trials](results/europe-960.md) require an updated generator and fresh coverage, format and publication checks. Do not reuse the earlier European reviews for that catalogue.

For Canada, check the [IWLS station results](results/iwls-90.md) and the complete [CHS notice](CHS-NOTICE.txt). This is a non-commercial evaluation derivative. It must not be used for navigation. Source acceptance alone does not verify the complete NOAA and Canadian forecast window.

### Earlier generator reviews

The [hydro change](https://github.com/bareboat-necessities/bbn-chartplotter/compare/ec5f23de2857e877600168ad53d6bdf4fa49ef14...350fd9057c5509c343099b71b08fa1f5bec5dd3e) changes forecast acquisition and availability. It leaves the vector exporter, artwork separation and terrain codecs intact. Source decisions retain the original scope. The [new terrain notices](../LICENSES/TERRAIN.md) cover the Copernicus credit and warning requirements for adapted public GLO-30 and GLO-90. Any unreviewed blended survey or additional input still blocks distribution. Historical manifests cannot satisfy the new pin.

The prior native Brazil build emitted input fingerprint `f56435a106192d284b099e54140f7bf8a0e2da5202e12b6757658f304e0f8726`. It retains the exact supported snapshot and contains only instructions. The previous hosted [provider acquisition](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/50972692471/job/157363015542) passed offline verification. Require the same validation on this pin.

The [NOAA agreement reader revision](https://github.com/bareboat-necessities/bbn-chartplotter/commit/b9c6da0d94ae7fd53bfc8a84340a580b16f45c5a) requires the reviewed terms identity in the manifest and retains the original exchange-set notice. Native Linux reference installation, rejection of missing and changed terms, mixed USB-batch assent, transport retry and relocated reopening passed. Platform reports and exact production builds must be recorded for this generator. The unchanged metadata-only Brazil snapshot regenerated locally with fingerprint `64adad4b609b3921659129c27345399c3535c91715bef1a2451a10b2905c3667` and zero payload files or volumes. The required hosted acquisition and offline tests remain.

The [selected-installation reader](https://github.com/bareboat-necessities/bbn-chartplotter/commit/a65ff873b0a910d4fc24699335680c02799a9f22) preserves catalogue browsing and installation of unrelated packs when an offered NOAA agreement changes. Native Linux transport and reference reader tests passed, including rejection of unknown NOAA terms and mixed USB selection. Brazil virtual metadata regenerated with fingerprint `f0c1791fb3d610c2baa1854973a91513cf426c2b359a0a0e21492979f21b8030`, 550 supported IDs, 616 footprints, and no payload. The [four current native jobs](https://github.com/bareboat-necessities/bbn-chartplotter/actions/runs/50981023652) passed with identical input. See [measurements](benchmarks.md). The Linux generator at the previous tooling revision reproduced Brazil's 550 identifiers, 616 footprints and zero payload bytes under input fingerprint `90a4ee71a90db32634eb213c43166bdc14ed428f25ce9686917366c14bde4fb8`. The first chart batch verified the previously reviewed Peru page digests and Australia West source catalogue. Each approval is limited to its exact recorded input. NOAA East matched the original national agreement digest.

### December 22 input review for reader 42301a92

[Batch 1](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/50983450114/job/157397872471) and [batch 2](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/50983450114/job/157397872600) verified the following OSEA inventories. Counts are per pack and can overlap. Times are hosted Linux amd64 seconds and exclude network transfer.

| Pack | Charts | Download bytes | Installed bytes | Cold preparation | Install |
| --- | ---: | ---: | ---: | ---: | ---: |
| osea-africa-mideast | 295 | 140276665 | 164067686 | 5.85 | 0.73 |
| osea-australia-east | 1490 | 481228367 | 649487672 | 23.12 | 2.94 |
| osea-australia-west | 1908 | 332926721 | 441227668 | 11.30 | 2.04 |
| osea-europe-north | 7527 | 4587093895 | 6285553806 | 276.62 | 35.83 |
| osea-europe-southeast | 2222 | 1132391821 | 1534262097 | 57.11 | 7.00 |

The Australian and European catalogue digests match the [reviewed editions](december-source-review.md#osea). Retain the ODbL notices, reusable database and attribution, including both Keller et al. credits for the European collection. This decision excludes subsequent catalogue changes and all relief derivatives.

For these five packs and the Peru instructions, `evidence_input_sha256` in [reviews.json](../reviews.json) identifies the original hosted evidence. Replaying the metadata and file fingerprint steps from [1c18d58](https://github.com/bareboat-necessities/bbn-charts-packs/commit/1c18d586beb384f456ee51a67125e9b2a4c68960) against the reported sources reproduced all six keys. The [updated tooling](https://github.com/bareboat-necessities/bbn-charts-packs/compare/1c18d586beb384f456ee51a67125e9b2a4c68960...81e737f0b80179527c4b5b5f304c8242a31b8e04) changes file fingerprints through utility exclusions. The six inputs have no NOAA content. Their metadata including notice hashes was identical before fingerprinting. Only the recomputed `input_sha256` is eligible for publication. The publisher must still receive a fresh verified build matching that key. The evidence key cannot authorize an upload.

### NOAA catalogue review

[NOAA East](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/50983450114/job/157397872471) verified 3,675 chart identities across six usage bands. Prepared and installed inventories matched byte for byte and all 15 local and installed PNG pairs matched. The partition assigned all 7,114 catalogue identities across four regions. This result covers one installed region. Each other region still needs its own successful build.

After removing the ZIP inventory step, the input fingerprints were recomputed from the reported source snapshots for NOAA East, the five OSEA regions and both virtual manifests. The original keys reproduced exactly and the metadata and licence hashes remained unchanged. The new keys apply only to matching fresh builds. Recipient assent and restrictions on independent third-party inputs still apply.

### Forecast retry and collection evidence

[Chartplotter 230](https://github.com/bareboat-necessities/bbn-chartplotter/pull/230) passed the [four native readers](https://github.com/bareboat-necessities/bbn-chartplotter/actions/runs/50990312387). Those reports belong to 094548c6. The [forecast retry](https://github.com/bareboat-necessities/bbn-chartplotter/pull/231) uses a new generator pin and requires separate native evidence.

[Batch 3](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/50983450114/job/157397872805) used 42301a92 on hosted Linux amd64. All four vector inventories matched after installation. All 35 local and installed image pairs had identical SHA-256 digests. The installed world terrain index, tile counts at every zoom and GEBCO 2026 source list matched the manifest.

| Pack | Charts or tiles | Download bytes | Installed bytes | Install seconds |
| --- | ---: | ---: | ---: | ---: |
| noaa-lakes-rivers | 1662 | 1219873333 | 1878629570 | 11.73 |
| noaa-west-north | 2116 | 2602682582 | 3731323081 | 19.88 |
| osea-australia-other | 261 | 36058554 | 43992811 | 0.48 |
| osea-japan | 1633 | 850588911 | 1217815807 | 6.28 |
| world-3d | 349525 | 609286952 | 956635299 | 2.70 |

The [changes to the compiler](https://github.com/bareboat-necessities/bbn-chartplotter/compare/42301a929d959cb0df28253b4a953cfe576d57b5...6611ce3ffa3a51cba59093b94de8e13d4a575d34) affect hydro acquisition, display and tests. The thirteen non-hydro source decisions are limited to the same editions and notices. Replaying each prior input reproduced its evidence hash. The proposed generator input hashes use the new pin and packaging sources. The Brazil instructions also regenerated under that pin with zero files and zero volumes. No prior artifact or reader report can authorize a release with a different pin. All packs require successful generation, installation and matching inputs before upload. Changed OSEA editions, including new bathymetry releases, require a separate source decision.

### Review of overlapping terrain inputs

The acquisition halo selects NOAA for Japan and Australia Other. NOAA West North uses Japanese inputs, and NOAA Pacific uses both Japanese and Australian inputs. Every regional terrain build uses the OSMSHP basemap. Check actual source keys in the manifest against the relevant reviewed catalogue hashes. A new upstream bathymetry release, including [Pacific additions](https://github.com/bareboat-necessities/osm-chart-tiles/pull/70), requires an independent review of the new notices and consumer support.

Review NOAA distribution at the collection level. Match the national catalogue, active inventory, original agreement and display agreement digests against the reviewed source snapshot. Apply the same checks to relief that uses NOAA depths. Keep source notices and resolve any independently identified restrictions before publication. No individual chart ZIP review or ZIP member report is required. Coverage and installed inventory checks still apply to every chart.

The following historical reference test changed the workflow only. It uses [the production C++ writer](https://github.com/bareboat-necessities/bbn-charts-packs/tree/b8eef52a989e57c76a8896f8f37233103d0ef07a) for all four reference packs. The production pin update changes no writer sources. Local Linux verification covered 127 vector meshes, four feature shards, four basemap levels, terrain and 90 days of hydro data. Brazil instructions regenerated with input fingerprint `17f20b147a0a75aa1d1eb79d56070650f60733cd1be11d6d78c13efeb40af589` and no payload. Hosted reports remain separate.

### Brazil metadata only

Reviewed the [Brazilian Navy restrictions](https://www.marinha.mil.br/chm/dados-do-segnav/cartas-raster) and the [2025-11-13 acquisition reference](https://github.com/chartcatalogs/br_rnc_archive/releases/tag/2025-11-13). Approve publication of BBN's declarative provider instructions, identifiers, footprint index and notices only. No permission is claimed for redistribution of the provider images, extracted rasters, archive, or a commercially derived chart product. A reference to the snapshot does not certify that the snapshot is current or authorize the host's redistribution.

The local C++ generator produced input fingerprint `b1b199b9f129380c3b173e596ded63f70163750ca53e54ae36ded36888ab707f`. The manifest has 550 distinct supported IDs and 616 indexed footprints, zero files, zero volumes and zero payload bytes. The operation is restricted to `brazil-raster` with redistribution disabled. The [earlier hosted acquisition](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/50960799025/job/157327264139) verified all 550 supported IDs after relocation. The earlier result provides context only. Each release must pass its own acquisition and offline verification checks. Coverage is limited to the supported snapshot index.

### Peru metadata only

Approve BBN instructions and catalogue references only. Retain [DHN](https://www.dhn.mil.pe/portal/cartas-raster) and [SEHINAV](https://www.dhn.mil.pe/sehinav/index.php?seccion=carta_raster) credits and restrictions. Bind a build only after checking both provider page digests and reconciling supported IDs against the downloaded catalogue. No image redistribution is approved.

The [Peru verification job](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/50972692471/job/157363015494) bound both provider page digests to 104 distinct supported IDs and 104 footprints. The manifest contains zero payload files and volumes. Direct acquisition and installation took 12.24 seconds on hosted Linux amd64. The relocated directory occupied 319,527,753 bytes and passed offline verification before removal. This covers the pinned supported list only.

### Worldwide GEBCO relief

The [GEBCO grid terms](https://www.gebco.net/data-products/gridded-bathymetry/terms-of-use) allow adaptation and redistribution of the published [2026 grid](https://www.gebco.net/data-products-gridded-bathymetry-data/gebco2026-grid). Preserve the citation, approximate sea-level datum, transformation notice, endorsement exclusions and navigation warning in [credits](../LICENSES/credits.md) and [terrain notices](../LICENSES/TERRAIN.md). Only the GEBCO 2026 grid is in scope. Imported, independently acquired and blended regional layers need separate review. Require the production grid and the complete 349,525-tile pyramid before approving a specific build.

The [world-3d run](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/50972692471/job/157363015539) installed 349,525 tiles across zoom 0 through 9. The installed terrain index matched the manifest at `a384d44a34954cce26e611732d3fd266c18692a14ccc14290ce8200830bcfa08`. The only reported layer was GEBCO 2026 at approximate mean sea level. Hosted Linux amd64 measured 609,380,074 compressed bytes, 956,655,248 installed bytes, 2.63 seconds to install and 1.57 seconds to verify.

The [world-shapes job](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/50972692471/job/157363015580) verified OSMSHP 2024.4 Low, Medium, High and Full. The review includes the four mesh fingerprints in `basemap_sources`. Replacing the files behind an unchanged catalogue requires fresh review.

### Verified OSEA builds

Each report below matched the reviewed catalogue, assigned every eligible chart across its collection, reopened an identical regional inventory and matched all visual comparisons on hosted Linux amd64 (five per test location). Timings exclude downloads.

| Report | Charts | Download bytes | Installed bytes | Install seconds | Verify seconds |
| --- | ---: | ---: | ---: | ---: | ---: |
| [osea-australia-west](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/50972692471/artifacts/17512985587) | 1908 | 332921451 | 441251713 | 2.04 | 0.82 |
| [osea-europe-northwest](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/50972692471/job/157363015514) | 4184 | 2869697615 | 4081257972 | 22.88 | 9.92 |
| [osea-europe-southwest](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/50972692471/job/157363015509) | 5702 | 1523488479 | 2087740310 | 12.53 | 5.72 |
| [osea-japan](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/50972692471/job/157363015564) | 1633 | 849996905 | 1217618668 | 4.18 | 2.23 |
| [osea-europe-southeast](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/50972692471/job/157363015568) | 2222 | 1132482491 | 1532946750 | 7.42 | 4.02 |
| [osea-australia-east](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/50972692471/artifacts/17512942512) | 1490 | 481516080 | 649818917 | 2.90 | 1.45 |
| [osea-europe-north](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/50972692471/artifacts/17513830033) | 7527 | 4591228730 | 6284099195 | 32.31 | 12.61 |
| [osea-africa-mideast](https://github.com/bareboat-necessities/bbn-charts-packs/actions/runs/50972692471/job/157363015488) | 295 | 140309165 | 164075347 | 0.67 | 0.29 |

### Canadian water levels

**This product is not to be used for navigation.**

**Organization licensee for IWLS derivatives — Bareboat Necessities**

Bareboat Necessities distributes BBN packs free of charge on GitHub. Canadian Hydrographic Service (CHS) data belong to the Crown in right of Canada. Their incorporation conveys no copyright to recipients and implies no endorsement by CHS, Fisheries and Oceans Canada or the Crown. Canadian derivatives are solely for non-commercial evaluation and must never be sold, used for profit or used to navigate.

The [CHS web services](https://www.tides.gc.ca/en/web-services-offered-canadian-hydrographic-service) and the open station inventory are distinct. The inventory supplies station names and positions. It grants no rights over IWLS time series. The combined exporter stores CHS-owned IWLS water-level predictions on a ten-minute grid, except where the provider supplies a native fifteen-minute grid. The [December 22 verification](results/iwls-90.md) covers both cadences. The reviewed inventory digest and eligible station count must match before a separate pack review. The [complete notice](CHS-NOTICE.txt) is included in the hydro pack, its manifest and the corresponding release description. See [Canadian predictions](support.md#canadian-iwls-predictions).

BBN offers the packs on GitHub at no charge. The [CHS licence](https://www.tides.gc.ca/en/licence-agreement) addresses non-profit derivatives in clause 10. A qualifying IWLS derivative must have no commercial purpose, sale, profit or navigational use. Free hosting alone does not establish those conditions. Keep Canadian values out of navigation calculations and safety guidance. Do not redistribute raw feeds or grant third parties rights to Crown data under the software licence.

For an IWLS derivative, use the complete prescribed clause 10 notice naming Bareboat Necessities. Show it prominently on the product and its release page. Preserve the Crown copyright, CHS credit and non-endorsement text. Preserve source metadata, datums, quality, collection dates and validity. Monitor CHS notices. If CHS terminates the licence, stop distribution and destroy the licensee's data copies within 15 days, including stored builds and releases. Restrictions survive termination.

The release warning is a summary. To prepare the mandatory product notice, save the four paragraphs of the [official clause 10 template](https://www.tides.gc.ca/en/licence-agreement) with its name placeholder intact. Use UTF-8, LF, a blank line between paragraphs, a final newline and no enclosing quotation marks. Run `native/bbn-pack publish iwls-notice clause10.txt > CHS-NOTICE.txt`. The tool verifies the reviewed template SHA-256 and inserts the organization from the source record. A change to the template requires review. Generating the notice neither accepts terms nor enables publication.

### Other sources

The approved scope for [NOAA CO-OPS](https://tidesandcurrents.noaa.gov/disclaimers.html) covers unannotated government station and prediction products only. Inspect each release for restrictions, dates, transformed fields and credit. The NOAA decision does not cover live observations, Canadian predictions or third-party harmonics. The approval for [OSM data](https://www.openstreetmap.org/copyright) requires attribution, an [ODbL](https://opendatacommons.org/licenses/odbl/1-0/) notice and access to the applicable adapted database. It cannot clear an entire mixed-source OSEA package. NOAA producer assent does not resolve third-party ENC rights or establish that arbitrary external extractors have accepted the terms. See the conditional distribution policy below.

The platform report URLs identify native reference-pack jobs only. Record physical board performance separately from hosted ARM64 evidence. No approval in this ledger is an endorsement by a provider.

## NOAA ENC derivatives

The publisher accepted the producer obligations in [section 3](https://charts.noaa.gov/ENCs/Agreement.shtml) on 21 December 2026, including full liability for the modified product. The [bundled agreement](../LICENSES/NOAA-ENC.txt) reproduces the NOAA exchange-set text with normalized whitespace and registered marks. The original `ENC_ROOT/USERAGREEMENT.TXT` from US1EEZ1M had SHA-256 `27b503af0727216809c8cc9cd73a8895073f43535f4e1bdba8b0b14c599f848f`. Check current upstream terms and third-party notices on every source review. The reviewed display text has a separate digest in the build and manifest.

The generator uses publisher assent only for its own installation check. BBN shows the agreement before downloading or activating ENC content, including terrain built with overlapping NOAA cells. Each recipient must agree in the viewer or explicitly pass `--accept-noaa-enc` after reading the terms. CO-OPS forecasts alone do not trigger this requirement. Keep the NOAA source link and notices with offline transfers. The public release links directly to the complete reviewed agreement and its origin before the asset list. See the [central release notices](release-notices.md). The manifest repeats the access condition and agreement identity. The native installer checks those terms against the displayed text before transferring or extracting volumes. Direct asset retrieval is container transport only. Anyone using a separate extractor must accept the displayed agreement before accessing NOAA chart data. This is a conditional distribution decision based on NOAA's published terms and own direct/scripted acquisition model. It does not provide server-side access control or document acceptance by arbitrary third-party tools. Do not treat producer assent as recipient assent. A fresh build must verify the original exchange-set notice digest and preserve the notice and supporting files. Check any independent third-party rights before approving that build.

## Raster restrictions

[Brazil DHN/CHM](https://www.marinha.mil.br/chm/dados-do-segnav/cartas-raster) retains copyright. Commercial reproduction, compilation and derivative use require separate authorization. The BBN acquisition path uses a dated third-party snapshot. Confirm the snapshot against the provider before relying on it. Peru DHN and SEHINAV prohibit commercial reproduction, compilation and transactions covering any part of their charts. BBN publishes acquisition instructions only. No image licence is conveyed by either manifest.

## Evidence accompanying a release

The manifest records the disclosure and SHA-256 of each accompanying notice. The release command compares these with the repository notices, checks the pinned generator and source fingerprint against the reviewed record, and refuses missing evidence. The GitHub release description identifies unofficial status, carriage limitations and source terms. Raster manifests contain credits and disclosure directly. Source approval for an adapted grid does not extend to every observation or chart used by its producer.

- [NOAA CO-OPS](https://tidesandcurrents.noaa.gov/disclaimers.html) permits reuse of unannotated public information. BBN converts time series and preserves station and prediction validity. The data are unofficial. The [CHS agreement](https://www.tides.gc.ca/en/licence-agreement) restricts commercial derivatives. IWLS derivatives require the separate Canadian review above. [XTide](https://flaterco.com/xtide/files.html) lists independently licensed sources. None is included by the NOAA exporter.
- [GEBCO grid terms](https://www.gebco.net/data-products/gridded-bathymetry-data) permit copying and adaptation with acknowledgement, no suggestion of endorsement and no misrepresentation. Preserve the safety disclaimer and describe the resampling. The [Copernicus DEM terms](https://dataspace.copernicus.eu/explore-data/data-collections/copernicus-contributing-missions/collections-description/COP-DEM) specify separate notices for modified GLO-30 and GLO-90 products. [TERRAIN.md](../LICENSES/TERRAIN.md) now includes the credits and both downstream warnings. The original December snapshot lacked the warnings. Only builds carrying the new notice digest are eligible for review. Check the complete grid list and underlying surveys independently.
- [Digital Earth Pacific](https://registry.opendata.aws/dep-satellite-derived-bathymetry/) and [AusBathyTopo 2023](https://knowledge.dea.ga.gov.au/data/external-data/ga-ausbathytopo-250m/) identify CC BY 4.0. Keep the authors, source, license, changes and original dates. Additional survey credits, mixed-source tiles, commercial-use restrictions and different editions need review against the actual terrain provenance. An attribution list alone cannot clear an unidentified survey.
- The [pinned upstream notices](https://github.com/bareboat-necessities/osm-chart-tiles/blob/3b5d303d979a98d6743af87bc3d0b50da429845c/OSEA-NOTICES.md) identify additional Pacific, European and Dutch datasets. Their notices are included conditionally so that a pack cannot imply coverage from a pending upstream change. Compare the deployed catalogue, underlying source edition and reader capabilities before approving those inputs.
- For Peru the [SEHINAV provider notice](https://www.dhn.mil.pe/sehinav/index.php?seccion=carta_raster) reserves rights and restricts commercial reproduction. Brazil and Peru are provider downloads only. No raster images, archives or extracted sheets enter release assets.

## Netherlands

[Regulation (EU) 2023/138, Annex 6](https://eur-lex.europa.eu/legal-content/EN/TXT/?uri=CELEX%3A32023R0138) requires covered Inland ENC and navigation-channel depth contour datasets to be available under CC BY 4.0 or equally or more permissive terms. [Directive 2019/1024, Article 1(2)(c)](https://eur-lex.europa.eu/eli/dir/2019/1024/oj/eng) excludes documents in which third parties hold intellectual property rights.

The [OSEA rights audit](https://github.com/bareboat-necessities/osm-chart-tiles/blob/main/docs/hydro-rights.md) records insufficient layer-specific terms for [Rijkswaterstaat](https://www.vaarweginformatie.nl/frp/main/infra/enc) exchanges 4857759746 and 4859770947. Do not redistribute their mixed SOUNDG, DEPARE or DEPCNT content, including derivatives in meshes or terrain, while partner ownership and scope remain unresolved. A general website copyright notice cannot clear these exchanges. This does not preclude independently licensed RWS-only channel contours. Preserve the edition, source identifiers and explicit reuse terms for such a layer before enabling it. [EMODnet gridded terrain](https://emodnet.ec.europa.eu/en/bathymetry) is a separate product with its own metadata. Never label interpolated grid values as official surveyed soundings.

A separable Dutch coastal input is available through BBN's existing `bathymetry_dtm_2024` reader. The [exact ERDDAP dataset metadata](https://erddap.emodnet.eu/erddap/info/bathymetry_dtm_2024/index.html) explicitly permits free use and redistribution and warns against navigation and safety-at-sea use. Credit the [EMODnet Bathymetry Consortium, DTM 2024](https://doi.org/10.12770/cf51df64-56f9-4a99-b1aa-36b8d7b743a1), retain the disclaimer and disclose clipping and resampling. This European marine grid cannot be assumed to cover every inland canal, nor does its licence grant access to the underlying partner survey layers.

### Separately licensed Dutch grids

[OSEA #72](https://github.com/bareboat-necessities/osm-chart-tiles/pull/72) identifies five independently sourced Rijkswaterstaat grids and records CC0 metadata in its [provenance table](https://github.com/bareboat-necessities/osm-chart-tiles/blob/4b9984b6d72ee79ae54d6f30faefa121a124a381/docs/data-provenance.md). [Chartplotter #229](https://github.com/bareboat-necessities/bbn-chartplotter/pull/229) merged the corresponding source identities. The [grid review](results/dutch-rws-72.md) checks the five original grid digests and terms. The [catalogue check](results/europe-72.md) covers all 1,190 archives of the December 22 update. Require the exact catalogue digest and the `nl-rws-grids` decision for each European vector or terrain input. A later revision needs its own verification. Include the [Dutch notices](../LICENSES/OSEA-NOTICES.md#dutch-channel-grids). Preserve NAP for Amsterdam, Vlissingen and Marsdiep and LAT for the IJmuiden and Rotterdam approaches. Show the partial-survey warning. These resampled contours and areas are for visual context only. They are not maintained through Notices to Mariners and must not supply safety depths or official soundings. This route does not clear the separate Inland ENC exchanges.
