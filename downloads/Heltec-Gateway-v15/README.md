# Heltec Gateway V15 — additive RAK V9 DQ1 telemetry support

**Candidate; Heltec WiFi LoRa 32 V4 OLED / ESP32-S3 / heltec-v4.** Based on published V14 R5 `51f112a6a44127a52220dcbfce1c87fd6a2125bb`. No OTA approval or live Worker deployment is part of this source change. Do not flash until verified CI publishes the application and checksums.

<!-- V15_RELEASE_LINKS_START -->
[Download V15 application BIN](https://github.com/canyoncountryadventure/firmware/raw/refs/heads/Heltec-Gateway-v15/downloads/Heltec-Gateway-v15/Heltec-Gateway-v15-11-30-26-r2.bin) · [Companion ZIP](https://github.com/canyoncountryadventure/firmware/raw/refs/heads/Heltec-Gateway-v15/downloads/Heltec-Gateway-v15/Heltec-Gateway-v15-11-30-26-r2.zip) · [BUILD.txt (SHA-256 and exact source)](https://github.com/canyoncountryadventure/firmware/raw/refs/heads/Heltec-Gateway-v15/downloads/Heltec-Gateway-v15/BUILD.txt) · [CI run](https://github.com/canyoncountryadventure/firmware/actions/runs/46453764112)
<!-- V15_RELEASE_LINKS_END -->

## Changes and compatibility

- DS1 24-byte water packets from V7/V8/V9 remain decoded and routed identically. MX2001, HOBO DM, environment, device/battery and soil packets are unchanged.
- New PRIVATE_APP DQ1 companion parser validates version, exact size, state, point count, offsets, QC ranges and bounds. Existing packet-ID duplicate guard applies. No change to station allowlist or automatic sensor freshness; DQ is not a stage reading.
- New water_quality JSON job uses existing Cloudflare HTTPS endpoint and TLS retry gate, with eight cloud queue slots reserved for normal traffic at admission. Legacy upload priority and existing queue depth remain. Sensor data union overlays companion bytes to limit extra RAM; no new task, timer, queue, radio transmission or DM command.
- DQ data is sent only to Cloudflare, never to legacy Vercel/Neon stage ingest. No synthetic stage or duplicate DS1 records. Individual raw distances, timestamps (null if RTC unavailable), spread, MAD, quality, state, missed count, sequence/offset and peak distance/time preserved. DQ does not carry calibration, rejected-burst retry count or exact event ID.
- V14 config/health protocol identity intentionally unchanged so existing V14 Worker controls continue working. Exact V15 build identified by signed OTA release label, source and app build version. No changes to watchdog, Wi-Fi, PSRAM allocator, OTA, scheduled DM, missing AUTO, heartbeat or diagnostics.
- [Complete V14 operations and incident history](../../README-V14.md) and [V14 release/rollback](https://github.com/canyoncountryadventure/firmware/tree/Heltec-Gateway-v14) retained. V13 R12 remains historical rollback baseline.

## Deployment and verification

1. Verify exact V15 CI and artifact hash. Preserve V14 R5 and currently installed image.
2. Before enabling DQ, inspect the **live** Worker/schema and merge only the additive water_quality route from this branch; apply [v15-quality-schema.sql](../../cloudflare/cces-mesh-remote/v15-quality-schema.sql). Do not replace newer live Worker code with an old snapshot. The candidate Worker stores companion records separately with node/packet unique key; old ingest remains untouched. For legacy stations add explicit IDs to mesh_water_quality_nodes only; do not add them to mesh_stations just for DQ (would redirect DS1 away from Vercel). Cloud stations already registered can ingest DQ. No migrations deployed here.
3. Register verified V15 application with existing signed OTA process only when explicitly approved. Verify boot, actual version, 15-min heartbeat, both existing ingestion routes, DIAG and auto-DM.
4. On one RAK V9 bench node only, enable ADAPT EXTENDED ON after receiver validation. Compare DS1 and DQ1, duplicate packet IDs, malformed input, multi-chunk windows, UTC missing, flood/recovery and queue pressure. ADAPT EXTENDED OFF disables companion without affecting DS1.
5. Dashboard hydrograph, QC display and flood notifications are a separate follow-up; this version does not claim those are live. Correlate by node/sequence plus receipt/time context, not sequence alone across reboot. Do not turn raw distances into stage without correct calibration. Companion is best effort; queue loss/reboot can lose data. Explicit alerts require backend logic and end-to-end testing.

## Downloads and rollback

[Full V15 README](../../README.md). [V14 R5 application BIN](https://github.com/canyoncountryadventure/firmware/raw/refs/heads/Heltec-Gateway-v14/downloads/Heltec-Gateway-v14/Heltec-Gateway-v14-11-28-26-r5.bin). App-only update; never erase bootloader, partitions, NVS or mesh configuration. No temperature compensation change.

### Flashing
Use existing signed OTA or established wired application-only procedure. Confirm the exact hardware target, BIN SHA-256 and source commit in BUILD.txt. Do not use factory BIN for normal OTA.
