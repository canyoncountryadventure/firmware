# Heltec Gateway V17 — targeted HOBO scheduled polling

**Target:** Heltec WiFi LoRa 32 V4 OLED, ESP32-S3. Based on verified V16 R1, preserving the signed OTA loader, 15-minute heartbeat, TLS/queue protections, DS1/DQ1, PH1 and legacy MX2001 ingest. **Published V17 R5; all CI jobs passed and signed OTA verified December 1, 2026.** Field acceptance is partial: boot and normal telemetry confirmed, targeted combined polling still needs live testing.

<!-- V17_RELEASE_LINKS_START -->
[Download V17 application BIN](https://raw.githubusercontent.com/canyoncountryadventure/firmware/a5f5ba3cc12e60ed01c815b8daf5bd3942065fd5/downloads/Heltec-Gateway-v17/Heltec-Gateway-v17-12-01-26-r5.bin) · [Companion ZIP](https://raw.githubusercontent.com/canyoncountryadventure/firmware/a5f5ba3cc12e60ed01c815b8daf5bd3942065fd5/downloads/Heltec-Gateway-v17/Heltec-Gateway-v17-12-01-26-r5.zip) · [BUILD.txt (SHA-256 and exact source)](https://raw.githubusercontent.com/canyoncountryadventure/firmware/a5f5ba3cc12e60ed01c815b8daf5bd3942065fd5/downloads/Heltec-Gateway-v17/BUILD.txt) · [CI run](https://github.com/canyoncountryadventure/firmware/actions/runs/46780926016)
<!-- V17_RELEASE_LINKS_END -->

Source: `f1bfb76ecd75e3d9c255eb4932202599ffd2200b`; immutable publication: `a5f5ba3cc12e60ed01c815b8daf5bd3942065fd5`; application BIN 2,266,624 bytes. SHA-256: `48c5fa73c0bdc8375f81da478c06a53975cb4d95b88ce2263bbb80a34cffd666`. Use the application BIN only for the signed loader; companion ZIP is not the OTA URL. Do not erase NVS or partitions.

## Verified deployment and configuration

- Approved December 1 at 6:57 PM MST; authenticated health at 7:05 PM confirmed `applied=heltec-v17-r5-20261201`. OTA authorization cleared automatically; config revision 35.
- Latest inspected health at 7:37 PM MST: HTTP 201, queue 0, zero reported TLS allocation failures. These are historical observations, not a current uptime guarantee.
- Cloudflare `cces-monitor` and `cces-mesh-remote` updated to matching seven-mode validators at approximately 7:06 PM MST. Schedule revision 7 was all OFF at the last check. No polling schedule activation implied.
- Heartbeat protocol label deliberately stays HELTEC-GATEWAY-V14; confirm exact installed release via signed OTA applied label.
- Pack Creek and Mill Creek automatic PH1 and manual pH route through Vercel to Neon `moab_watersheds`; Cloudflare retains scheduling, gateway health/OTA and companion telemetry for its own registered nodes. The watershed table/CSV includes MX2501 separately. [Live watershed dashboard](https://seutahwatersheds.vercel.app/).


## Scheduled mode compatibility

| ID | Dashboard option | Radio command(s) | Pack Creek | Mill Creek |
|---|---|---|---|---|
| 0 | Standard HOBO | READ | Yes | Yes |
| 1 | Ultrasonic | WATER READ | Yes | No |
| 2 | Legacy READ + WATER | WATER READ, READ | Yes | No |
| 3 | MX2001 | READ MX2001 | Yes | Yes |
| 4 | MX2501 | READ MX2501 | Yes | Yes |
| 5 | All HOBOs | READ MX2001, READ MX2501 | Yes | Yes |
| 6 | All sensors | WATER READ, READ MX2001, READ MX2501 | Yes | No |

Use Administration → DM Controls → Scheduled Polling. Select station, interval and mode; save, then confirm device revision and result masks. Pack Creek: All sensors; Mill Creek: All HOBOs only after Seeed V8 setup and manual tests. Slots are independent; overlapping masks for the same station are rejected. All HOBOs is two targeted DMs, not a single READ ALL.

Existing persistent mode IDs 0=READ, 1=WATER READ, 2=BOTH (legacy READ plus WATER READ) remain unchanged. New modes: 3=READ MX2001; 4=READ MX2501; 5=both HOBOs; 6=all sensors. Combined modes send sequential targeted requests instead of one ambiguous READ ALL, allowing independent validation and bounded failure handling. The gateway tracks requested/successful sensor bits: 1=level or legacy HOBO, 2=ultrasonic, 4=pH. Poll completion records partial failure, rather than dropping other sensors after one fails. Targeted requests allow 125 seconds for BLE handover; no new automatic pH rescue watch. Manual DM reply parser accepts the exact MX2501 response, validates ranges and MAC, queues to the same Neon ingest as automatic watershed PH1, labels source=heltec_dm and uses sequence zero as a placeholder (DM has no record sequence). Existing MX2001 temperature remains dashboard default. The live Neon schema and Vercel ingest now accept MX2501.

Pack Creek supports all modes; Mill Creek supports HOBO-only modes and must reject ultrasonic modes. Cottonwood's existing water-only selection remains. Other legacy stations retain READ. Duplicate overlapping sensor selections are rejected. Cloudflare validators and admin UI have been updated and verified. Confirm Mill Creek's actual pH logger MAC and end-to-end receipt before enabling its combined mode. V16 remains rollback; keep existing schedule until both sensor and gateway firmware are verified.

## Field acceptance

Verify exact source/CI/hash, flash or explicitly approve signed OTA, confirm boot and heartbeat. Test each targeted command separately, both combined modes, a missing pH logger, two sequential successful sensor replies, correct queue destinations, duplicate rejection and legacy stations. Confirm desired versus actual poll slots and per-sensor result masks. Do not change unrelated recovery or timing settings. Physical gateway boot and normal upload are confirmed; combined polling, targeted pH reply delivery and long-duration reliability remain to be verified.

[Rollback V16](https://github.com/canyoncountryadventure/firmware/tree/Heltec-Gateway-v16).

## Prior release notes — historical only

The following V16/V15 descriptions document their original release state, not current V17 routing or backend readiness. For rollback use the exact prior application image.

# Heltec Gateway V16 — MX2501 PH1 ingest

**Heltec WiFi LoRa 32 V4 OLED / ESP32-S3. Based on verified V15 R2.** V16 adds validated PH1 automatic pH, water temperature and electrode mV packets to the existing bounded Cloudflare companion queue. MX2001, DS1, DQ1, legacy Vercel upload, DM scheduling, TLS safeguards, heartbeat/config identity and OTA loader remain unchanged. No change to RAK firmware.

<!-- V16_RELEASE_LINKS_START -->
[Download V16 application BIN](https://github.com/canyoncountryadventure/firmware/raw/refs/heads/Heltec-Gateway-v16/downloads/Heltec-Gateway-v16/Heltec-Gateway-v16-12-01-26-r1.bin) · [Companion ZIP](https://github.com/canyoncountryadventure/firmware/raw/refs/heads/Heltec-Gateway-v16/downloads/Heltec-Gateway-v16/Heltec-Gateway-v16-12-01-26-r1.zip) · [BUILD.txt (SHA-256 and exact source)](https://github.com/canyoncountryadventure/firmware/raw/refs/heads/Heltec-Gateway-v16/downloads/Heltec-Gateway-v16/BUILD.txt) · [CI run](https://github.com/canyoncountryadventure/firmware/actions/runs/46755450476)
<!-- V16_RELEASE_LINKS_END -->

PH1 is exactly 23 bytes, PH/version 1, three float32 BE values (pH, C, mV), human-order six-byte MAC and sequence uint16 BE. Nonfinite/out-of-range values, malformed lengths, version and invalid MAC rejected. The new packet uses the existing dedupe and queue; eight slots reserved for ordinary telemetry. PH1 is not a stage or environmental temperature record, does not alter missing-AUTO tracking, and is never sent to the old legacy Vercel ingest. The worker must accept mx2501 separately before OTA. Stage/dashboard temperature remain MX2001. The pH logger temperature is retained separately. Dashboard rendering and Neon pH ingest are separate follow-ups. PH1 receipt is best effort, not historical replay. Gateway identity remains V14 in heartbeat; signed applied OTA label distinguishes V16.

Deploy only exact published application BIN with SHA-pinned URL and verified CI; use existing signed OTA manifest. Rollback: [V15 R2](https://github.com/canyoncountryadventure/firmware/tree/Heltec-Gateway-v15). Verify applied version, health, both prior telemetry paths, new PH1 data, and queue stability. No flash erase. Physical end-to-end validation pending.

## Inherited V15 operations


**Published V15 R2; initial OTA deployment verified November 30, 2026. Heltec WiFi LoRa 32 V4 OLED / ESP32-S3 / heltec-v4.** Based on published V14 R5 `51f112a6a44127a52220dcbfce1c87fd6a2125bb`. Long-term operational stability and DQ1 end-to-end validation remain pending. Verify hardware target, exact release and checksum before flashing.

<!-- V15_RELEASE_LINKS_START -->
[Download V15 application BIN](https://github.com/canyoncountryadventure/firmware/raw/refs/heads/Heltec-Gateway-v15/downloads/Heltec-Gateway-v15/Heltec-Gateway-v15-11-30-26-r2.bin) · [Companion ZIP](https://github.com/canyoncountryadventure/firmware/raw/refs/heads/Heltec-Gateway-v15/downloads/Heltec-Gateway-v15/Heltec-Gateway-v15-11-30-26-r2.zip) · [BUILD.txt (SHA-256 and exact source)](https://github.com/canyoncountryadventure/firmware/raw/refs/heads/Heltec-Gateway-v15/downloads/Heltec-Gateway-v15/BUILD.txt) · [CI run](https://github.com/canyoncountryadventure/firmware/actions/runs/46453764112)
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

[Flashing guide](downloads/Heltec-Gateway-v15/README.md). [V14 R5 application BIN](https://github.com/canyoncountryadventure/firmware/raw/refs/heads/Heltec-Gateway-v14/downloads/Heltec-Gateway-v14/Heltec-Gateway-v14-11-28-26-r5.bin). App-only update; never erase bootloader, partitions, NVS or mesh configuration. No temperature compensation change.
