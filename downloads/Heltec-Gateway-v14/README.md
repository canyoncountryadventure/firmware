# Heltec Gateway V14

**Target: Heltec WiFi LoRa 32 V4 OLED (ESP32-S3), PlatformIO heltec-v4.** Candidate, not yet field-certified. Do not flash a different hardware target. The BIN is the application-only image; use the existing signed OTA approval path, or the established wired flashing procedure for this board. Do not overwrite the bootloader, partition table or stored configuration with this application BIN. The ZIP contains companion build files. 

<!-- V14_RELEASE_LINKS_START -->
[Download V14 application BIN](https://github.com/canyoncountryadventure/firmware/raw/refs/heads/Heltec-Gateway-v14/downloads/Heltec-Gateway-v14/Heltec-Gateway-v14-11-28-26-r5.bin) · [Companion ZIP](https://github.com/canyoncountryadventure/firmware/raw/refs/heads/Heltec-Gateway-v14/downloads/Heltec-Gateway-v14/Heltec-Gateway-v14-11-28-26-r5.zip) · [BUILD.txt (SHA-256 and exact source)](https://github.com/canyoncountryadventure/firmware/raw/refs/heads/Heltec-Gateway-v14/downloads/Heltec-Gateway-v14/BUILD.txt) · [CI run](https://github.com/canyoncountryadventure/firmware/actions/runs/46163471398)
<!-- V14_RELEASE_LINKS_END -->

## Operating behavior

- Configuration every 5 minutes; compact heartbeat every 15 minutes (96 routine records/day instead of 288). Boot, failure and configuration changes can expedite health. Full diagnostics hourly and on failure or explicit request; verbose mode temporarily restores 5-minute health. Sensor ingestion stays immediate.
- Four independent persistent scheduled DM slots, OFF by default. Select supported station, READ/WATER/BOTH and interval; 3 hours is available. One-time polling and existing clock-aligned missing-AUTO watches remain separate. Saved state survives reset. A recent successful queued reply can coalesce overlapping scheduled/rescue work; delivery to the backend is tracked separately.
- Commands: HELP, STATUS, NET, MEM, DIAG (two paced packets), DIAG 1, DIAG 2, CRASHLOG, SCHED STATUS, SCHED 1 MILL 1HR READ, SCHED 1 OFF, DM STATUS MILL, SYNC, REBOOT. Existing AUTO DM and POLL commands retained. Remote changes apply after a successful config check. Local/cloud conflicts require explicit reconciliation.
- Preventive reboot defaults to 12 hours, with OFF, 24 hours and 7 days configurable. Recovery safeguards and PSRAM TLS allocator retained. Adaptive flood sampling belongs to RAK firmware, not this release.

## Deployment order

1. Verify CI success for the exact source commit in BUILD.txt and the application SHA-256; preserve working R12. 
2. Apply additive D1 migration `cloudflare/cces-mesh-remote/v14-schema.sql` only after inspecting the existing schema; deploy compatible remote Worker and dashboard while preserving bindings, secrets and unrelated pages. Verify R12 config and data ingestion remain operational. 
3. Register the published V14 application and unique release label with the existing signed OTA manager. Approve only this verified image; verify boot phase 4 and automatic OTA disable.
4. Confirm the new boot time, independent backend delivery, 15-minute normal heartbeat, hourly full diagnostics, four-slot reconciliation and persistence, real radio DIAG reception, actual scheduled and missing-AUTO delivery, and at least two hours of continuous uptime. Then monitor overnight and the full preventive reboot cycle.

## Rollback

[Known working R12 BIN](https://raw.githubusercontent.com/canyoncountryadventure/firmware/18847a4b324325e8ccdaa0590a14f1e25813cf9a/downloads/Heltec-Gateway-v13/Heltec-Gateway-v13-11-27-26-r12.bin) · [R12 ZIP](https://raw.githubusercontent.com/canyoncountryadventure/firmware/18847a4b324325e8ccdaa0590a14f1e25813cf9a/downloads/Heltec-Gateway-v13/Heltec-Gateway-v13-11-27-26-r12.zip) · [R12 build metadata](https://github.com/canyoncountryadventure/firmware/blob/18847a4b324325e8ccdaa0590a14f1e25813cf9a/downloads/Heltec-Gateway-v13/BUILD.txt).

R12 application SHA-256: `3fa163071f9fdb2139bcb90b7e01d1a417ac58ef8f77957261fedba767f602a1`. R12 completed boot 65's twelve-hour cycle and returned online at boot 66. V14 schema is additive and V14 controls are separate; the R12 config contract remains supported. Do not roll back or delete monitoring data. Physical radio reception and long-duration V14 operation must still be demonstrated.
