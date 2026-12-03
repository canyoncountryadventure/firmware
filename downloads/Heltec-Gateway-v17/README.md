# Heltec Gateway V17 R5 — targeted HOBO polling and watershed pH

<!-- DOC_AUDIT_20261202_START -->
## Release status and version selection — December 2, 2026

Historical V17 R5 targeted dual-HOBO polling/pH release. Superseded by V18–V20. Its Vercel/Neon primary-write instructions describe the earlier deployment; current watershed writing is native Cloudflare.

[Complete firmware version index](https://github.com/canyoncountryadventure/firmware/blob/field-self-recovery-v2/README.md). Download links below were checked against GitHub file metadata; published links are pinned where the publication ref was available. Read the checksum/build manifest for the exact revision. Existing commands and deployment notes below apply to **this version**, and dated incident notes are historical. A build or published file does not establish field stability. Application updates and bootloader upgrades are separate; use the matching hardware's update method and preserve identity, keys and calibration.
<!-- DOC_AUDIT_20261202_END -->

**Hardware:** Heltec WiFi LoRa 32 V4 OLED / ESP32-S3 (`heltec-v4`). **Published, CI passed and signed OTA verified in the Moab gateway on December 1, 2026.** This is a historical gateway release, not an nRF52 field-radio image; V20 is the current Moab application.

<!-- V17_RELEASE_LINKS_START -->
- [Application-only BIN](https://raw.githubusercontent.com/canyoncountryadventure/firmware/a5f5ba3cc12e60ed01c815b8daf5bd3942065fd5/downloads/Heltec-Gateway-v17/Heltec-Gateway-v17-12-01-26-r5.bin) — 2,266,624 bytes; use this for signed gateway OTA.
- [Companion ZIP](https://raw.githubusercontent.com/canyoncountryadventure/firmware/a5f5ba3cc12e60ed01c815b8daf5bd3942065fd5/downloads/Heltec-Gateway-v17/Heltec-Gateway-v17-12-01-26-r5.zip) — 11,059,094 bytes; not the OTA loader input.
- [BUILD.txt — source and SHA-256](https://raw.githubusercontent.com/canyoncountryadventure/firmware/a5f5ba3cc12e60ed01c815b8daf5bd3942065fd5/downloads/Heltec-Gateway-v17/BUILD.txt) · [Passing CI](https://github.com/canyoncountryadventure/firmware/actions/runs/46780926016) · [V16 rollback](https://github.com/canyoncountryadventure/firmware/tree/Heltec-Gateway-v16).
<!-- V17_RELEASE_LINKS_END -->

Source: `f1bfb76ecd75e3d9c255eb4932202599ffd2200b`. Publication: `a5f5ba3cc12e60ed01c815b8daf5bd3942065fd5`. Application SHA-256: `48c5fa73c0bdc8375f81da478c06a53975cb4d95b88ce2263bbb80a34cffd666`. Links are pinned to the exact published artifacts. Compare the checksum locally before installing.

## Verified deployment and remaining tests

- Signed OTA approved Dec 1 at 18:57:35 MST; verified boot at 19:02:49 MST. OTA authorization cleared automatically at configuration revision 35.
- Last checked heartbeat 19:37:59 MST: applied `heltec-v17-r5-20261201`, HTTP 201, empty queue, zero TLS allocation failures and zero failed OTA attempts. These are recorded checks, not a live health promise.
- Gateway protocol/heartbeat identity remains `HELTEC-GATEWAY-V14` for compatibility. The applied OTA label identifies the actual release.
- Cloudflare admin and remote configuration validators now accept all seven modes and display independent sensor results. Schedule revision 7 was synchronized with four slots OFF at the last check. No schedule was enabled as part of this documentation update.
- Pack Creek MX2501 record at 19:31:45 MST (pH 8.3363) confirms post-install Neon receipt. The watershed production dashboard was updated to show MX2501 rows, separate pH/temperature/mV columns and CSV exports.
- Mill Creek dual-logger field operation, manual pH end-to-end delivery and combined scheduled polling still require physical acceptance. CI and verified boot do not establish long-term field reliability.

## Polling — Administration > DM Controls

| Persistent ID | Mode | Actual DM command(s) | Station scope |
|---|---|---|---|
| 0 | Standard HOBO | READ | Legacy HOBO stations, Pack and Mill |
| 1 | Ultrasonic | WATER READ | Pack and South Cottonwood |
| 2 | Legacy both | WATER READ, READ | Pack |
| 3 | MX2001 | READ MX2001 | Pack and Mill |
| 4 | MX2501 | READ MX2501 | Pack and Mill |
| 5 | All HOBOs | READ MX2001, READ MX2501 | Pack and Mill |
| 6 | All sensors | WATER READ, READ MX2001, READ MX2501 | Pack only |

Combined modes issue separate targeted commands, rather than a single READ ALL; independent response masks use bits 1=HOBO/level, 2=ultrasonic, 4=pH. A missing sensor does not cancel the other phases. Targeted HOBO response budget is 125 seconds per attempt to allow BLE handover. Duplicate overlapping station/sensor selections are rejected. Existing mode IDs, four-slot schedule, signed revision reconciliation, hourly missing-AUTO policy, watchdog, TLS protections, 15-minute heartbeat and diagnostic controls are preserved. V17 does not add a separate pH missing-AUTO rescue watch. Keep the other legacy stations on READ. Mill Creek has no ultrasonic: select All HOBOs only after its Seeed V8 and both logger locks are verified. Pack Creek uses RAK V11; All sensors is appropriate once the operator elects to enable combined polling.

## Data routing and sensor integrity

Pack Creek (1949224949) and Mill Creek (1683604927) automatic PH1 and validated manual MX2501 replies are sent through the ordinary authenticated Vercel ingest to Neon `moab_watersheds`. Cloudflare handles scheduling, gateway health and signed OTA; other approved Cloudflare pH nodes retain their existing route. No diversion of legacy MX2001 or DS1 observations. The Pack Creek logger MAC is D6:72:72:0F:FD:05; Mill Creek's actual pH MAC must be confirmed in the field, not guessed.

PH1 is exactly 23 bytes: PH/version 1, three big-endian float32 values (pH, C, mV), six human-order MAC bytes, big-endian uint16 sequence. The manual reply parser validates ranges and MAC and labels the DM source `heltec_dm` with sequence 0 as a placeholder (not a logger sequence). Neon validates and deduplicates by station/packet ID. Preserve each sensor's own temperature; MX2001 remains the primary dashboard temperature and stage/discharge source at Pack Creek. MX2501 is not a stage measurement. The V15 DS1/DQ1 companion handling remains inherited. PH1 and DQ1 are best effort, not historical replay.

## Install and acceptance

Use the exact application BIN and manifest checksum with the existing signed Cloudflare OTA loader. Never erase bootloader, NVS, partitions or mesh configuration to install this release. Verify applied label, heartbeat, queue depth, HTTP success and automatic clearing of authorization after boot. Test separate MX2001 and MX2501 manual replies, all-sensor and HOBO-only scheduling, failure of one logger, preservation of legacy telemetry and real Neon receipt. Compare cloud versus device revision and success masks. Check dashboard values and source labels. Do not enable unverified combined polls on an old single-logger node.

[Watershed dashboard](https://seutahwatersheds.vercel.app/) · [RAK V11](https://github.com/canyoncountryadventure/firmware/tree/RAK-Water-Distance-HOBO-v11) · [Seeed V8](https://github.com/canyoncountryadventure/firmware/tree/Seeed-HOBO-Safe-v8) · [Historical V14 operations](README-V14.md).

## Historical release notes (not current deployment instructions)

# Heltec Gateway V16 — MX2501 PH1 ingest

**Heltec WiFi LoRa 32 V4 OLED / ESP32-S3. Based on verified V15 R2.** V16 adds validated PH1 automatic pH, water temperature and electrode mV packets to the existing bounded Cloudflare companion queue. MX2001, DS1, DQ1, legacy Vercel upload, DM scheduling, TLS safeguards, heartbeat/config identity and OTA loader remain unchanged. No change to RAK firmware.

<!-- V16_RELEASE_LINKS_START -->
[Download V16 application BIN](https://github.com/canyoncountryadventure/firmware/raw/6dadd5de9b853327483bda41665e7780f6651127/downloads/Heltec-Gateway-v16/Heltec-Gateway-v16-12-01-26-r1.bin) · [Companion ZIP](https://github.com/canyoncountryadventure/firmware/raw/6dadd5de9b853327483bda41665e7780f6651127/downloads/Heltec-Gateway-v16/Heltec-Gateway-v16-12-01-26-r1.zip) · [BUILD.txt (SHA-256 and exact source)](https://github.com/canyoncountryadventure/firmware/raw/6dadd5de9b853327483bda41665e7780f6651127/downloads/Heltec-Gateway-v16/BUILD.txt) · [CI run](https://github.com/canyoncountryadventure/firmware/actions/runs/46755450476)
<!-- V16_RELEASE_LINKS_END -->

PH1 is exactly 23 bytes, PH/version 1, three float32 BE values (pH, C, mV), human-order six-byte MAC and sequence uint16 BE. Nonfinite/out-of-range values, malformed lengths, version and invalid MAC rejected. The new packet uses the existing dedupe and queue; eight slots reserved for ordinary telemetry. PH1 is not a stage or environmental temperature record, does not alter missing-AUTO tracking, and is never sent to the old legacy Vercel ingest. The worker must accept mx2501 separately before OTA. Stage/dashboard temperature remain MX2001. The pH logger temperature is retained separately. Dashboard rendering and Neon pH ingest are separate follow-ups. PH1 receipt is best effort, not historical replay. Gateway identity remains V14 in heartbeat; signed applied OTA label distinguishes V16.

Deploy only exact published application BIN with SHA-pinned URL and verified CI; use existing signed OTA manifest. Rollback: [V15 R2](https://github.com/canyoncountryadventure/firmware/tree/Heltec-Gateway-v15). Verify applied version, health, both prior telemetry paths, new PH1 data, and queue stability. No flash erase. Physical end-to-end validation pending.

## Inherited V15 operations


**Published V15 R2; initial OTA deployment verified November 30, 2026. Heltec WiFi LoRa 32 V4 OLED / ESP32-S3 / heltec-v4.** Based on published V14 R5 `51f112a6a44127a52220dcbfce1c87fd6a2125bb`. Long-term operational stability and DQ1 end-to-end validation remain pending. Verify hardware target, exact release and checksum before flashing.

<!-- V15_RELEASE_LINKS_START -->
[Download V15 application BIN](https://github.com/canyoncountryadventure/firmware/raw/4f329abec3437d36b39c301e3ba05573b5d94e1c/downloads/Heltec-Gateway-v15/Heltec-Gateway-v15-11-30-26-r2.bin) · [Companion ZIP](https://github.com/canyoncountryadventure/firmware/raw/4f329abec3437d36b39c301e3ba05573b5d94e1c/downloads/Heltec-Gateway-v15/Heltec-Gateway-v15-11-30-26-r2.zip) · [BUILD.txt (SHA-256 and exact source)](https://github.com/canyoncountryadventure/firmware/raw/4f329abec3437d36b39c301e3ba05573b5d94e1c/downloads/Heltec-Gateway-v15/BUILD.txt) · [CI run](https://github.com/canyoncountryadventure/firmware/actions/runs/46453764112)
<!-- V15_RELEASE_LINKS_END -->

## Deployment status — November 30, 2026

- CI regression tests, compilation and publication passed for R2. Signed OTA approved at 09:03 MST; confirmed boot at 09:05 MST. OTA authorization automatically cleared; no failed OTA attempts were reported.
- Initial post-install checks: Cloudflare HTTP 200, Vercel HTTP 201, empty upload queue, no TLS allocation failures. The 10:19 MST check reported 64 minutes uptime and no unexpected reboots. These are historical observations, not a live health guarantee.
- Heartbeat/config identity remains V14 intentionally; use the authenticated OTA record and exact application release to identify V15 R2.
- **Keep RAK `ADAPT EXTENDED OFF` until the live Cloudflare intake/schema and receiver tests are complete.** Gateway support is installed, but extended storage, dashboard QC displays and flood alerts are not yet validated or deployed as part of this release. Standard DS1 telemetry continues independently.

## Changes and compatibility

- DS1 24-byte water packets from V7/V8/V9 remain decoded and routed identically. MX2001, HOBO DM, environment, device/battery and soil packets are unchanged.
- New PRIVATE_APP DQ1 companion parser validates version, exact size, state, point count, offsets, QC ranges and bounds. Existing packet-ID duplicate guard applies. No change to station allowlist or automatic sensor freshness; DQ is not a stage reading.
- New water_quality JSON job uses existing Cloudflare HTTPS endpoint and TLS retry gate, with eight cloud queue slots reserved for normal traffic at admission. Legacy upload priority and existing queue depth remain. Sensor data union overlays companion bytes to limit extra RAM; no new task, timer, queue, radio transmission or DM command.
- DQ data is sent only to Cloudflare, never to legacy Vercel/Neon stage ingest. No synthetic stage or duplicate DS1 records. Individual raw distances, timestamps (null if RTC unavailable), spread, MAD, quality, state, missed count, sequence/offset and peak distance/time preserved. DQ does not carry calibration, rejected-burst retry count or exact event ID.
- V14 config/health protocol identity intentionally unchanged so existing V14 Worker controls continue working. Exact V15 build identified by signed OTA release label, source and app build version. No changes to watchdog, Wi-Fi, PSRAM allocator, OTA, scheduled DM, missing AUTO, heartbeat or diagnostics.
- [Complete V14 operations and incident history](README-V14.md) and [V14 release/rollback](https://github.com/canyoncountryadventure/firmware/tree/Heltec-Gateway-v14) retained. V13 R12 remains historical rollback baseline.

## Deployment and verification checklist (future installs and pending backend work)

1. Verify exact V15 CI and artifact hash. Preserve V14 R5 and currently installed image.
2. Before enabling DQ, inspect the **live** Worker/schema and merge only the additive water_quality route from this branch; apply [v15-quality-schema.sql](cloudflare/cces-mesh-remote/v15-quality-schema.sql). Do not replace newer live Worker code with an old snapshot. The candidate Worker stores companion records separately with node/packet unique key; old ingest remains untouched. For legacy stations add explicit IDs to mesh_water_quality_nodes only; do not add them to mesh_stations just for DQ (would redirect DS1 away from Vercel). Cloud stations already registered can ingest DQ. No migration has been deployed as part of this firmware release.
3. For future installations, register verified V15 application with the existing signed OTA process only when explicitly approved. Verify boot, actual version, 15-min heartbeat, both existing ingestion routes, DIAG and auto-DM. The initial gateway OTA is already confirmed; long-duration monitoring and full operational checks remain open.
4. On one RAK V9 bench node only, enable ADAPT EXTENDED ON after receiver validation. Compare DS1 and DQ1, duplicate packet IDs, malformed input, multi-chunk windows, UTC missing, flood/recovery and queue pressure. ADAPT EXTENDED OFF disables companion without affecting DS1.
5. Dashboard hydrograph, QC display and flood notifications are a separate follow-up; this version does not claim those are live. Correlate by node/sequence plus receipt/time context, not sequence alone across reboot. Do not turn raw distances into stage without correct calibration. Companion is best effort; queue loss/reboot can lose data. Explicit alerts require backend logic and end-to-end testing.

## Downloads and rollback

[Flashing guide](downloads/Heltec-Gateway-v15/README.md). [V14 R5 application BIN](https://github.com/canyoncountryadventure/firmware/raw/51f112a6a44127a52220dcbfce1c87fd6a2125bb/downloads/Heltec-Gateway-v14/Heltec-Gateway-v14-11-28-26-r5.bin). App-only update; never erase bootloader, partitions, NVS or mesh configuration. No temperature compensation change.
