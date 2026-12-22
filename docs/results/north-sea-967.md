# North Sea vector trial with build 967

The [December 22 update](europe-72.md) supplies ten Rijkswaterstaat depth attachments. Each applies at both Approach and Harbor. The planner assigns eight of the ten pairs to North Sea. It assigns the other two to Britain, which covers the Channel side of the 4° E boundary. To cover Vlissingen and the western Rotterdam approach as well as Amsterdam, select both regions.

The native reader reopened all 444 selected chart IDs and all 16 expected Dutch IDs in this region. The prepared and installed inventories matched. The [Britain trial](#britain-and-the-channel) independently verified the remaining four IDs. The seven-region union and the strict size limit for each region must pass before promotion.

## Local Linux amd64 trial

[Build 967](reader-967.md) used the same reviewed Europe catalogue, four shards and four depth shades. Cold preparation produced 1,344,574 feature records. The warm run found 444 of 444 cached meshes with zero chart decoding, mesh preparation or feature commits.

| Phase | Seconds |
| --- | ---: |
| Source retrieval and checks | 56.01 |
| Cold preparation | 144.73 |
| Warm preparation check | 1.72 |
| Compression | 20.91 |
| Offline installation | 20.72 |
| Verification | 11.89 |

The single volume measured 1,607,866,526 bytes compressed and 2,309,223,834 bytes installed. The installer peaked at 69,420 KiB. The volume was hashed before cleanup. These timings include contention with other local checks.

* Generation input SHA-256 `6c2ef80d904fc97df45c01e57f9bc52e9aa8c7435259e1f5dc29cc130d0aefee`
* Volume SHA-256 `e64550bc81813b4dc73fc6111badf8f701a067f181ebc8dfc1c437c39aeaa432`
* Installed inventory SHA-256 `451215221fc369555047243dbee230b8729bd13b959abe857f1dc9bf66ff2ac7`

The installed and local renderings matched byte for byte in all five Amsterdam views using software Vulkan. These digests compare the PNG files themselves.

| View | Matched SHA-256 |
| --- | --- |
| amsterdam-day | `2958efad2c2d13d36b771f57d82c8e928f505e8a070def1e2f20b212dc2d403e` |
| amsterdam-dusk | `afefc4e60a22d47fca2bb667e2d0484307cf2c95072762fe409fdb0aba0213c2` |
| amsterdam-night | `83a08afdd0185aa7909107763b751985cbb5d918534cd0b8a09e2e7fc2edfd0f` |
| amsterdam-rotated | `9b1c4724ac5548079bdac23cdfd1a4bfdc357fe737397dd3b09e4d75240a59c7` |
| amsterdam-tilted | `d2b2c431eb78c61a3d0b98a36e4bf9a9a913bc2398dad601d11d41574aecdc1f` |

## Britain and the Channel

The same build and European catalogue supplied all 3,942 expected chart IDs in Britain. The installed inventory includes bands 4 and 5 of both `35000000_512500000` and `37500000_517500000`. The two installed regions therefore account for all 20 chart IDs associated with the ten Dutch attachments. This checks inventory membership. The Portsmouth and Amsterdam images do not show every attachment.

The local Linux amd64 trial prepared 1,176,100 features. The 1,612,789,598-byte volume installed 2,206,596,315 bytes in 16.83 s with a peak installer RSS of 69,404 KiB. Verification took 11.34 s. Warm preparation decoded no charts and produced no new meshes or feature commits. Day, dusk, night, rotated and tilted Portsmouth renderings matched their local counterparts byte for byte.

* Generation input SHA-256 `150d2586491eb348964b8490e12c12fb3ebb34bdce368e5ef79b7c4057cd2a7b`
* Volume SHA-256 `81ece614d547a602b29353f24d32e459d2af5c1b4a21d3821df06181aa90c155`
* Installed inventory SHA-256 `7c738328a0a871c5303ef8403cfbd6ce70baba219758ab25417cc40ff6c71018`

Preserve the [Dutch source conditions](dutch-rws-72.md), partial-survey warning and distinct vertical datums. **Not for navigation.**
