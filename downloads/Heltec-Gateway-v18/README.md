# Heltec Gateway V18 — Cloudflare watershed uploads

<!-- DOC_AUDIT_20261202_START -->
## Release status and version selection — December 2, 2026

Historical Cloudflare endpoint migration release. Superseded by V19/V20. V18 still uses the older clock-aligned rescue policy; select V19/V20 for elapsed missed-transmission polling.

[Complete firmware version index](https://github.com/canyoncountryadventure/firmware/blob/field-self-recovery-v2/README.md). Download links below were checked against GitHub file metadata; published links are pinned where the publication ref was available. Read the checksum/build manifest for the exact revision. Existing commands and deployment notes below apply to **this version**, and dated incident notes are historical. A build or published file does not establish field stability. Application updates and bootloader upgrades are separate; use the matching hardware's update method and preserve identity, keys and calibration.
<!-- DOC_AUDIT_20261202_END -->

Hardware: **Heltec WiFi LoRa 32 V4 OLED / ESP32-S3**, PlatformIO `heltec-v4`. Based on verified V17 R5 and its publication documentation, commit `4149af4f53a3d02b64385a57580331953fdfedd8`.

**Installed on the Moab gateway by signed application-only OTA.** The authenticated gateway reported `applied=heltec-v18-r1-20261201`, OTA phase 4 and a verified boot on December 1, 2026 at 11:35 PM MST. Cloudflare recorded `verified-boot` and disabled OTA at configuration revision 37. The December 2 morning checks showed continuous uptime, successful HTTP 201 uploads, zero queued telemetry and no TLS allocation failures. Both ultrasonic sensors continued reporting. No manual flash is needed for this completed endpoint migration.

The retained `HELTEC-GATEWAY-V14` firmware string is the compatibility protocol identifier. Use the applied OTA label, verified release manifest and subsequent telemetry to identify this V18 installation. These observations do not constitute a hardware readback of the entire flash image. The 72-hour observation period remains in progress.

<!-- V18_RELEASE_LINKS_START -->
[Download V18 application BIN](https://raw.githubusercontent.com/canyoncountryadventure/firmware/11b32382ef4ba482e7916efb5829e76b1d0d23eb/downloads/Heltec-Gateway-v18/Heltec-Gateway-v18-12-01-26-r1.bin) · [Companion ZIP](https://raw.githubusercontent.com/canyoncountryadventure/firmware/11b32382ef4ba482e7916efb5829e76b1d0d23eb/downloads/Heltec-Gateway-v18/Heltec-Gateway-v18-12-01-26-r1.zip) · [BUILD.txt (SHA-256 and exact source)](https://raw.githubusercontent.com/canyoncountryadventure/firmware/11b32382ef4ba482e7916efb5829e76b1d0d23eb/downloads/Heltec-Gateway-v18/BUILD.txt) · [CI run](https://github.com/canyoncountryadventure/firmware/actions/runs/46818128293)
<!-- V18_RELEASE_LINKS_END -->

## Endpoint change

Primary uploads use `https://cces-watersheds.raspy-lake-a7f4.workers.dev/api/ingest`, authenticated by the existing ingest key supplied from the GitHub repository secret. Ordinary watershed telemetry and Pack/Mill MX2001, DS1 and MX2501 pH target native Cloudflare D1 storage. Each measurement retains its packet identity, timestamps, route, raw payload and separate sensor temperature. Emergency KV backup requires the Worker backup binding.

Sensors 1 and 2 keep their independent `cces-mesh-remote /v10/ingest` route. Remote control, signed OTA, diagnostics and health use their existing Cloudflare endpoint. Radio identity, PKI, channels, Wi-Fi, calibration, allowlist and polling settings are inherited without changes.

## Preserved features

All seven V17 polling modes, four schedule slots, independent sensor result masks, 125-second targeted reply budget, hourly missing-AUTO fallback, hourly rescue, manual replies, watchdog, network recovery, bounded independent upload queues, TLS safeguards, signed revision reconciliation, DQ1 and PH1 validation, source labels, 15-minute heartbeat and OTA rollback remain inherited. Compatibility identity stays `HELTEC-GATEWAY-V14`; the applied OTA label identifies V18.

| ID | Mode | Commands | Scope |
| --- | --- | --- | --- |
| 0 | Standard HOBO | READ | Existing HOBO stations |
| 1 | Ultrasonic | WATER READ | Pack, South Cottonwood |
| 2 | Legacy both | WATER READ, READ | Pack |
| 3 | MX2001 | READ MX2001 | Pack, Mill |
| 4 | MX2501 | READ MX2501 | Pack, Mill |
| 5 | All HOBOs | READ MX2001, READ MX2501 | Pack, Mill |
| 6 | All sensors | WATER READ, READ MX2001, READ MX2501 | Pack |

V18 adds no pH missing-AUTO rescue watch. Mill Creek has no ultrasonic. Its pH MAC and dual-logger field operation still require physical acceptance; do not guess a MAC or enable unverified combined polling. Pack Creek's pH MAC lock remains D6:72:72:0F:FD:05.

## Build and installation

The V18 workflow runs inherited compatibility checks, builds `heltec-v4`, and publishes only the tested current branch. Dated application BIN and companion ZIP files include `BUILD.txt` with exact source, CI run and SHA-256. Use the **application BIN** through the existing signed OTA loader. The ZIP is a companion archive. Never factory erase or overwrite NVS, partitions, identity or bootloader.

Before OTA, reconcile source data, enable the writer with the existing key, configure backup and preserve alert state/provider delivery. After OTA, verify the applied V18 label, cleared authorization, HTTP 201, draining queue and newly received D1 data. Check MX2001 stage/temperature, separate MX2501 pH/temperature/mV, route/source labels, sensor 1/2 continuity, scheduling and heartbeat. Build or boot success alone does not complete acceptance.

## Rollback

[Exact V17 R5 BIN](https://raw.githubusercontent.com/canyoncountryadventure/firmware/a5f5ba3cc12e60ed01c815b8daf5bd3942065fd5/downloads/Heltec-Gateway-v17/Heltec-Gateway-v17-12-01-26-r5.bin) · [V17 BUILD.txt and checksum](https://raw.githubusercontent.com/canyoncountryadventure/firmware/a5f5ba3cc12e60ed01c815b8daf5bd3942065fd5/downloads/Heltec-Gateway-v17/BUILD.txt).

Coordinate writer and alert ownership before returning to the Vercel endpoint, then reconcile Cloudflare-only readings. Retain both databases and old endpoints during observation; never discard new data.

[Branded watershed workspace](https://watersheds.canyoncountryecological.com/) · [V17 full documentation](https://github.com/canyoncountryadventure/firmware/tree/Heltec-Gateway-v17).
