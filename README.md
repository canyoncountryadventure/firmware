# Seeed HOBO Safe V9 — dual HOBO + AHT air temperature/humidity

<!-- DOC_AUDIT_20261202_START -->
## Release status and version selection — December 2, 2026

Published application-only V9 for Chew can nodes; adds optional AHT20-compatible air temperature/humidity to the V8 dual-HOBO base. Physical acceptance pending. This AIR command family is different from Heltec V20 AQ commands.

[Complete firmware version index](https://github.com/canyoncountryadventure/firmware/blob/field-self-recovery-v2/README.md). Download links below were checked against GitHub file metadata; published links are pinned where the publication ref was available. Read the checksum/build manifest for the exact revision. Existing commands and deployment notes below apply to **this version**, and dated incident notes are historical. A build or published file does not establish field stability. Application updates and bootloader upgrades are separate; use the matching hardware's update method and preserve identity, keys and calibration.
<!-- DOC_AUDIT_20261202_END -->

**Target:** Seeed XIAO nRF52840 + Wio-SX1262 (`seeed_xiao_nrf52840_kit`), derived from V8. Published V9 application-only UF2 and OTA ZIP; physical validation remains pending. Retains V8 dual HOBO, V7 CRC preference journaling, BLE recovery and direct DFU.

## Published V9 downloads

Exact compiled source `f65301bcde544c81039671e984ebd4278cdd3596`. Manifest: `MAC_CALLBACK_FIX=R2`, `PREFS_JOURNAL=V7`, `DUAL_HOBO=V8`, `AIR_SENSOR=V9_AHT20_CRC_D6_D7`.

- UF2 SHA-256: `0f0c63f9c0331a4f29bb86bce47842f23362921b7d9e4ac42155562ae85bf65d`
- OTA ZIP SHA-256: `8d0b107a87dd5908585935c11ff8822d1598c931fe977450afea08af14533df8`

- [V9 USB application UF2](https://raw.githubusercontent.com/canyoncountryadventure/firmware/3085b7a181f3b8730a66f20ce2217fc4df0ecca4/downloads/Seeed-HOBO-Safe-v9.uf2)
- [V9 BLE OTA ZIP](https://raw.githubusercontent.com/canyoncountryadventure/firmware/3085b7a181f3b8730a66f20ce2217fc4df0ecca4/downloads/Seeed-HOBO-Safe-v9-OTA.zip)
- [V9 SHA-256 and source manifest](https://raw.githubusercontent.com/canyoncountryadventure/firmware/3085b7a181f3b8730a66f20ce2217fc4df0ecca4/downloads/Seeed-HOBO-Safe-v9-BUILD.txt)
- [V9 CI status](https://github.com/canyoncountryadventure/firmware/actions?query=branch%3ASeeed-HOBO-Safe-v9)
- [V8 rollback/reference](https://github.com/canyoncountryadventure/firmware/tree/Seeed-HOBO-Safe-v8)

A 404 means not published. Compare the manifest SHA-256 before flashing. Application-only; bootloader 2.6.1 is a separate one-time upgrade. No factory erase.

## Air sensor wiring (large side pins)

| Sensor | Seeed |
|---|---|
| GND | GND |
| 3V3 | 3V3 |
| SDA | D6 |
| SCL | D7 |

Use 3.3 V logic and short wires. D4/D5 are LoRa pins; do not connect there. GPS UART moves to NFC pads: disconnect any GPS wired to D6/D7. V9 supports calibrated AHT20/AHT21-compatible address 0x38 seven-byte CRC frames. Exact pictured part is unverified; six-byte-only AHT10 and other chip types are not supported by this driver. No sensor required for HOBO operation. Invalid, absent or busy sensor yields no fabricated readings. Use a shaded ventilated enclosure; do not submerge.

## Air DM commands

| DM | Behavior |
|---|---|
| AIR READ | Fresh air temperature C/F and humidity reply |
| AIR STATUS | Interval, last valid sample and age, transmit/error counts |
| AIR AUTO | Current interval |
| AIR AUTO ON | Enable at 60 min |
| AIR AUTO OFF | Disable automatic air; manual still available |
| AIR AUTO 5–1440 | Interval in minutes, e.g. AIR AUTO 15 |
| AIR HELP | Reference |

Case-insensitive, addressed to this node only. Default hourly; settings saved through V7 CRC journal. Invalid saved settings fail closed. Independent from HOBO scheduler. One manual read at a time. Automatic packets use Meshtastic TELEMETRY_APP environment metrics, C and percent RH, without stage/distance; primary channel and airtime checks. Retry after congestion or failure. Manual replies are text, not extra automatic broadcasts. Native AHT registration disabled for V9 to prevent duplicate reads. Gateway/dashboard humidity retention may need a separate change.

## Acceptance

Verify VERSION = SEEED HOBO SAFE V9, both HOBO locks and READ/AUTO STATUS, AIR READ, AIR STATUS, automatic telemetry and accurate air readings; test AIR AUTO OFF, AIR AUTO 5 and reboot retention, then restore desired interval. Confirm normal HOBO operation without sensor attached. V9 has not been physically validated.

## Verified BLE OTA procedure — Seeed only

**Operator-tested December 1, 2026:** The original Seeed XIAO bootloader 0.6.1 (November 12, 2021; Board-ID `Seeed_XIAO_nRF52840_Sense`; S140 7.3.0) was upgraded to Meshtastic bootloader **2.6.1** (November 10, 2026; Board-ID `nRF52840-SeeedXiaoSense-v1`; S140 7.3.0 unchanged). After the upgrade, nRF still stalled at Connecting when starting from normal application Bluetooth mode. Sending the mesh DM `DFU` and connecting directly to `XIAO_DFU` in nRF successfully completed one OTA upload.

### One-time bootloader upgrade (matching Sense board ID only)

- Export radio configuration and confirm the board ID in `INFO_UF2.TXT` by double-pressing reset.
- For the confirmed XIAO Sense board with S140 7.3.0, use the official [bootloader 2.6.1 no-SoftDevice UF2](https://github.com/meshtastic/nRF52_Bootloader/releases/download/2.6.1/update-xiao_nrf52840_ble_sense_bootloader-2.6.1_nosd.uf2). Check the [official release](https://github.com/meshtastic/nRF52_Bootloader/releases/tag/2.6.1) for other board variants; do not cross-flash.
- Copy the bootloader UF2 to the mounted drive, allow restart, then double-press reset and confirm `INFO_UF2.TXT` reports 2.6.1 and S140 7.3.0. The TXT file is generated by the bootloader; it is not a flash file. The Factory-Erase family line does not mean an erase occurred.
- Install the custom V9 application UF2 if needed. Do not use factory-erase files. Bootloader and application upgrades are separate; normal application-only updates retain the installed bootloader.

### Preferred nRF OTA method

1. Disconnect the target Seeed from the Meshtastic phone app.
2. From another mesh radio, send the target a direct message containing exactly `DFU`.
3. Allow the target to enter its BLE bootloader; close the Meshtastic app to avoid competing connections.
4. Open nRF Device Firmware Update and select the advertising device **`XIAO_DFU`**, not the normal Meshtastic radio name.
5. Select the custom [Seeed V9 OTA ZIP](https://raw.githubusercontent.com/canyoncountryadventure/firmware/3085b7a181f3b8730a66f20ce2217fc4df0ecca4/downloads/Seeed-HOBO-Safe-v9-OTA.zip), and compare its SHA-256 against the [current download manifest](https://raw.githubusercontent.com/canyoncountryadventure/firmware/3085b7a181f3b8730a66f20ce2217fc4df0ecca4/downloads/Seeed-HOBO-Safe-v9-BUILD.txt). Disable high MTU if the uploader exposes that setting.
6. Start the upload and allow it to finish and the radio to restart. Reconnect in Meshtastic; send `VERSION` and verify SEEED HOBO SAFE V9, original identity/region/channels/keys, and both HOBO locks. A stock Meshtastic version string alone does not identify the custom build. Do not substitute an official stock application package.

**Validation limits:** One successful operator-reported BLE OTA upload using the direct DFU procedure is confirmed; repeated OTA cycles, retention of all settings after the update, and long-term field/power-cut reliability are not yet verified. The normal-app-to-DFU transition remains suspect; use the direct bootloader procedure rather than treating the application Bluetooth disconnect timeout as a bootloader fix. USB application-only UF2 remains the fallback. This procedure applies to Seeed XIAO only, not RAK or Heltec.

## Dual-HOBO station setup (e.g. Castle Valley 3)

For a HOBO-only installation without a wired AHT sensor, send `AIR AUTO OFF` and verify `AIR STATUS`. This stops air broadcasts; it does not disable HOBO readings or mesh operation. For the V9 targeted logger commands below, use **uppercase command words**; the exact published V9 parser compares `LOCK MX2501`, `READ MX2001`, `READ MX2501`, `READ ALL`, and `UNLOCK MX2501` case-sensitively. AIR commands are case-insensitive. Do not assume every command accepts lowercase.

1. Confirm original mesh identity, region, channels, keys, and `VERSION` = SEEED HOBO SAFE V9.
2. Isolate MX2001 from MX2501 until `LOGGER` shows the correct primary, then send `LOCK`. Confirm `READ` and valid STATUS.
3. Send `LOCK MX2501 AA:BB:CC:DD:EE:FF` with the actual pH logger MAC. The secondary is journaled independently; the original lock is preserved.
4. Verify `LOGGER` and `AUTO STATUS` show both slots and their independent pointers/counts. `READ MX2001`, `READ MX2501`, `READ ALL` (two replies); plain `READ` selects primary in dual mode, legacy behavior otherwise. `UNLOCK MX2501` while primary active removes only the pH lock, then `UNLOCK` may remove primary. This HOBO-only build has no ultrasonic `WATER READ` command.
5. Validate both automatic streams, manual reads, pH/temperature/mV against HOBOconnect, lock retention after reboot and full preventive cycle. Do not enable recurring dual polls until both radios and gateway are verified.

One central link rotates between the two known MACs, verifies expected model, retains per-slot RAM record pointers and bounded handover. New readings only; no historical replay. A 45-second visit and 120-second targeted request budget bound failures. Short logger intervals are best effort. Aggregate recovery health still follows valid STATUS; per-logger missing detection is visible in slot diagnostics, not a separate hardware-reset trigger. Other standalone HOBO loggers use their legacy single-link path. MX2001 automatic uses standard telemetry; pH uses PH1. Gateway polling and manual pH decoding are separate from Seeed operation. Current gateway is [Heltec V20 R14](https://github.com/canyoncountryadventure/firmware/tree/Heltec-Gateway-v20), with Cloudflare ingest. CV3 (`!26966f7a`) can be polled through Monitor > DM polling > Additional scheduled DM polls > Castle Valley 3 > 1 hr > All HOBOs, or `POLL CV3 HOBO` sent to Heltec Hub. The CV3 rescue watchdog is temperature-only; use recurring dual-HOBO polling for stage and pH. On December 7, CV3 returned both stage (0.67 ft) and pH (8.40) via Heltec DM; these confirm the specific logger paths but do not by themselves prove the installed V9 image, automatic reporting, reboot retention or endurance. Mill Creek now has a separate RAK mapping; do not copy CV3 MAC addresses to another site.

## Reboot and field diagnostics

- Preventive reboot: 12 hours of uptime plus deterministic per-node stagger (0–600 seconds), with 15-second drain window. Hardware watchdog: 90 seconds. These are distinct mechanisms.
- `VERSION`, `WATCHDOG`, `UPTIME`, `DIAG`, `LOGGER`, `AUTO STATUS`, `BLE DIAG` and `BLE RESET STATUS` are useful checks. Use `BLE RESET AUTO 120` for the default stale-recovery repeat interval (first stale recovery at 15 minutes); `BLE RESET AUTO OFF` disables timed BLE recovery, not the normal scheduled reboot. `HOBO RESTART` restarts logger acquisition.
- Verify each assigned logger separately; aggregate health can remain healthy while one logger is stale. A bootloader advertising successfully is not proof that the application is healthy. If USB application startup or BLE fails, record bootloader ID, serial log and reset cause before changing firmware. Avoid factory erase.

## V7 inherited configuration protection and limitations

### Root-cause audit and safeguards

Mill Creek stopped reporting November 30 at 09:23 MST. Last battery telemetry was 85% / 4.007 V. Owner subsequently found default name and unset region *before* attempting BLE flash. Exact trigger is not proven; no device serial log was available. Confirmed source risks: nRF52 SafeFile removes the original before writes and bypasses readback; NodeDB discarded close failures and formatted LittleFS on save retry; nRF52 corruption handler requested format on next boot; pinned Adafruit InternalFS erased seven pages on mount failure; legacy/factory install could erase /prefs.

V7 journals critical mesh protobufs (identity, security/region/config, channels, module/UI configuration) and HOBO lock/model/recovery interval in two alternating files under the existing paths with .a/.b suffixes. Header contains magic, generation, exact payload size and CRC32 covering header fields and payload. New writes only replace the inactive slot; they are read back and compared before success. An interrupted write leaves the last validated slot intact. Identical values with two valid slots do not write again. A failed or uncertain slot read prevents a write. Existing protobufs are migrated after successful decode; legacy files are retained as fallback, **not** continuously mirrored. HOBO unlock uses a saved tombstone and reports failure instead of falsely claiming it unlocked. A damaged/missing peer slot is seeded on subsequent successful mesh boot/save. Journal is bounded to 4096 bytes per critical protobuf, with no duplicate of the large node cache. Insufficient space or memory causes save failure, not formatting.

All ordinary save-retry and assertion-triggered filesystem formatting paths are suppressed for V7. A build-time patch to the pinned Adafruit framework allows automatic initialization only when every word in the seven-page filesystem is erased. Nonblank mount failure retries every 30 seconds without erasing or accessing unmounted storage. If evidence of a stored critical mesh file exists but no copy decodes, boot enters preservation mode rather than silently replacing it. Factory-install flag is forbidden at compile time; intentional administrative factory reset remains available on a bootable node.

**Limits:** the 28 KiB LittleFS is shared by both copies; total filesystem destruction, complete external erase, exhausted storage, or physical flash damage is not solved by logical redundancy. A separate raw-flash backup was deliberately not implemented: the bootloader's swap/erase boundaries are not verified and writing reserved flash could cause a worse failure. Legacy fallback may be stale after migration. Downgrade requires exporting/restoring current radio settings because V6 ignores journal files. An existing erased config cannot be reconstructed automatically. Noncritical node cache is not journaled. A permanent mount failure may require local USB recovery, and is deliberately preferable to automatic data loss. BLE final disconnect is controlled by the bootloader and is not fixed by this application-only image. One direct DFU OTA upload has been reported successful; repeated OTA and physical power-cut validation remain pending.


The V7 two-slot journal remains in use; V8 extends it to the secondary lock. Preserve exports and use a spare for power-cut and BLE testing. The separate bootloader upgrade and direct DFU procedure have one successful operator-reported OTA test; field and configuration-retention validation remain pending.
