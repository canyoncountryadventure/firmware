# CCA Heltec Sensor Gateway v4

<!-- DOC_AUDIT_20261202_START -->
## Release status and version selection — December 2, 2026

Version-specific historical or specialist reference. Keep its original hardware, logger, wiring and acceptance scope; do not substitute another family's firmware. See [Heltec-Gateway-v20](https://github.com/canyoncountryadventure/firmware/tree/Heltec-Gateway-v20) for the later family documentation.

[Complete firmware version index](https://github.com/canyoncountryadventure/firmware/blob/field-self-recovery-v2/README.md). Download links below were checked against GitHub file metadata; published links are pinned where the publication ref was available. Read the checksum/build manifest for the exact revision. Existing commands and deployment notes below apply to **this version**, and dated incident notes are historical. A build or published file does not establish field stability. Application updates and bootloader upgrades are separate; use the matching hardware's update method and preserve identity, keys and calibration.
<!-- DOC_AUDIT_20261202_END -->

> **Heltec Gateway v4:** gateway ingestion, mesh forwarding, Wi-Fi OTA, Vercel/Neon forwarding, and direct local HOBO BLE are active. The shared SX1262 recovery path is retained; HTTPS upload is bounded to 4 seconds and repeated radio recovery failure schedules a whole-node reboot.





**Canonical Heltec branch:** `Heltec-Gateway-v4`  
**Gateway hardware:** Heltec WiFi LoRa 32 V4 OLED  
**PlatformIO target:** `heltec-v4`  
**Cloud path:** Heltec -> Vercel ingest -> Neon PostgreSQL -> dashboard

This branch is the single source of truth for the CCA Heltec gateway. It is intentionally sensor-agnostic: existing sensor inputs stay supported as new sensor types are added.

## What is preserved

The gateway currently preserves the working paths for:

- sandstone/moisture + PIR packets from field nodes;
- HOBO MX2001 water-level + temperature packets;
- standard Meshtastic environmental temperature telemetry, including MX2201 temperature;
- Meshtastic device telemetry, including battery percentage/voltage used by the Hidden Valley monitoring path;
- mesh packet metadata needed by the Vercel/Neon ingest path;
- Wi-Fi HTTPS upload from the Heltec to `/api/ingest`;
- Wi-Fi OTA support on the Heltec V4.

Existing wire/database schemas are kept backward-compatible so the current dashboard and Neon ingestion do not break while names and modules are cleaned up.

## Useful DM commands

Direct local HOBO BLE support is active in the Heltec V4 gateway.

| Command | What it does |
|---|---|
| `LOGGER` | Shows the connected/selected HOBO model, MAC, BLE RSSI, logger interval, and lock state. |
| `READ` | Requests an immediate fresh HOBO reading without disturbing automatic next-record tracking. |
| `LOCK` | Persists the selected HOBO BLE MAC so the gateway reconnects to that logger after reboot. |
| `UNLOCK` | Clears the saved HOBO assignment and returns to logger discovery. |

The direct reader supports MX2001, MX2201, and MX2203. Successful automatic local readings are queued to the Meshtastic mesh and the existing Vercel/Neon HTTP gateway path.

## Architecture

```text
REMOTE FIELD SENSORS
  PIR / moisture / HOBO / battery / future sensors
              |
              v
        Meshtastic LoRa
              |
              v
CCA HELTEC SENSOR GATEWAY
  - accepts current packet formats
  - uploads to Vercel / Neon
  - direct local HOBO BLE scan/lock/read
              |
       +------+------+
       |             |
       v             v
 Meshtastic       HTTPS
   mesh         Vercel / Neon
```

The Heltec is the aggregation point. New sensor types should be added as independent parsers/adapters rather than by creating a new gateway branch for every sensor.

## GitHub build

Use the dedicated workflow:

```text
Actions -> Build CCA Heltec Sensor Gateway -> Run workflow
```

That workflow always builds the correct OLED target:

```text
heltec-v4 / esp32s3
```

The reusable build workflow injects `HOBO_HTTP_GATEWAY_INGEST_KEY` for both `heltec-v4` and `heltec-v4-tft`; the OLED build therefore receives the cloud credential during GitHub Actions builds.

## Wi-Fi OTA

Normal Meshtastic TCP API:

```text
4403
```

ESP32 Unified OTA loader:

```text
3232
```

The Heltec V4 uses the Meshtastic Unified OTA flow. Do not erase flash for routine updates; preserve NVS/configuration and the working OTA loader.

## Repository rules

1. `Heltec-Gateway-v4` is the current Heltec gateway release branch.
2. Do not create location-specific gateway branches such as Hidden Valley or sensor-specific gateway branches.
3. Location, logger identity, and sensor assignments belong in configuration/data, not branch names.
4. Keep existing sensor parsers working when adding a new one.
5. Do not rename or remove a wire/database schema until the ingest API and Neon migration are ready.
6. GitHub Actions is the normal build path; Wi-Fi OTA is the normal Heltec flash path.

See [`docs/CCA_HELTEC_SENSOR_GATEWAY.md`](docs/CCA_HELTEC_SENSOR_GATEWAY.md) for the operational specification and [`docs/BRANCH_MAP.md`](docs/BRANCH_MAP.md) for branch status.


## V4 self-recovery and diagnostics

Heltec Gateway V4 now carries platform-appropriate field recovery instead of the Nordic-only recovery code:

- 90-second ESP32 task watchdog for a stalled main loop;
- automatic whole-node recovery after repeated SX1262 recovery failure;
- a preventive reboot every 12 hours on the Heltec V4 gateway;
- RTC-retained previous-boot uptime and failure breadcrumbs across warm/watchdog/software resets;
- a small `heltecdiag` NVS snapshot written at boot so the latest abnormal-reset/event record can survive a later power disconnect;
- `DIAG` or `CRASHLOG` by Meshtastic DM returns boot count, reset reason, previous uptime, last recovery event, and last abnormal reset;
- `CLEAR DIAG` clears only the dedicated diagnostic namespace and does not erase Meshtastic configuration;
- `WATCHDOG` reports the active 90-second watchdog and 12-hour preventive reboot policy.

Diagnostic event attribution currently records HOBO STATUS-recovery exhaustion, SX1262 recovery exhaustion, and intentional 12-hour maintenance reboots. An uninstrumented hard freeze is still identified by the ESP32 reset reason (for example `TASK_WDT`) even when there was no subsystem breadcrumb immediately before it.
