# Seeed HOBO Safe V8 R3 — dual HOBO monitoring with V7 persistence

## R3 correction — December 2, 2026

**Candidate; do not flash until R3 CI and app-only checks pass.** Mill Creek V8 had valid MX2001 readings, a saved MX2501 address, zero pH STATUS pointer/interval and targeted timeouts. Pack Creek's corrected RAK V11 (e8ee933) has real pH and stage packets. R3 ports its connectable/model advertisement checks, GATT setup and recovery guards, scanner lifecycle mutex and guarded handover. Existing active-target MAC selection remains intact; the original RAK MAC bug is not established in Seeed. STATUS notifications are accepted only during a STATUS request. The pH probe failure is now named in BLE DIAG. The 45-second visit, 120-second targeted request, 3-second read window, PH1 decoder, standard stage telemetry, V7 journal, bootloader and logger locks are retained. No ultrasonic or V9 air feature is imported. Physical dual-logger validation remains required; the precise Mill Creek cause is unproven.

### R3 downloads (available only after green CI and publication)

- [R3 application USB UF2](https://raw.githubusercontent.com/canyoncountryadventure/firmware/field-self-recovery/downloads/Seeed-HOBO-Safe-v8-R3.uf2)
- [R3 Nordic BLE OTA ZIP](https://raw.githubusercontent.com/canyoncountryadventure/firmware/field-self-recovery/downloads/Seeed-HOBO-Safe-v8-R3-OTA.zip)
- [R3 manifest and SHA-256](https://raw.githubusercontent.com/canyoncountryadventure/firmware/field-self-recovery/downloads/Seeed-HOBO-Safe-v8-R3-BUILD.txt)
- [R3 CI runs](https://github.com/canyoncountryadventure/firmware/actions/workflows/build_seeed_hobo_v8.yml)

A 404 means not published. Check the manifest source commit against this branch. The original pinned V8 downloads below remain rollback artifacts. Use the direct `DFU` / `XIAO_DFU` procedure below with the R3 ZIP, or application-only UF2. Verify identity, region/channels and both locks after update; send `LOGGER`, `READ MX2001`, `READ MX2501` separately (allow two minutes per read), `READ ALL`, `AUTO STATUS`, and `BLE DIAG`. Verify against HOBOconnect, both automatic streams, missing-secondary behavior and reboot retention. Do not unlock the working primary. Mill Creek assigned MX2001 F3:D3:B4:A2:51:EB and MX2501 F4:5E:4C:E3:AF:48 per operator screenshots. HOBO reporting follows logger STATUS interval, not an independent hourly DM setting.


**Target:** Seeed XIAO nRF52840 + Wio-SX1262 (`seeed_xiao_nrf52840_kit`). HOBO only, no ultrasonic sensor. **Published; CI, compilation and app-only package verification passed.** V8 remains a field-test candidate; no physical deployment or power-cut acceptance has been confirmed. It retains V7 non-destructive configuration recovery, CRC journals, and existing four-model decoder. V7 built successfully; publication failed because its verifier did not allow the Nordic manifest's harmless `dfu_version` metadata. V8 permits that field but still requires an application-only package and byte/address checks.

## Downloads — published application-only V8

- [V8 application USB UF2](https://raw.githubusercontent.com/canyoncountryadventure/firmware/70c6d1efcdfa5d069e6069581ad95a9bd47ce08a/downloads/Seeed-HOBO-Safe-v8.uf2)
- [V8 Nordic BLE OTA ZIP](https://raw.githubusercontent.com/canyoncountryadventure/firmware/70c6d1efcdfa5d069e6069581ad95a9bd47ce08a/downloads/Seeed-HOBO-Safe-v8-OTA.zip)
- [Build manifest, exact source and SHA-256](https://raw.githubusercontent.com/canyoncountryadventure/firmware/70c6d1efcdfa5d069e6069581ad95a9bd47ce08a/downloads/Seeed-HOBO-Safe-v8-BUILD.txt)
- [Passing CI run](https://github.com/canyoncountryadventure/firmware/actions/runs/46780675980)
- [V7 recovery design](https://github.com/canyoncountryadventure/firmware/tree/Seeed-HOBO-Safe-v7)

Source revision: `a3555e28c27b66cf157b6c4d3d71d866d9804e37`. UF2: 1,516,544 bytes; OTA ZIP: 759,285 bytes. Pinned publication links verified in GitHub; manifest reports `PREFS_JOURNAL=V7`, `DUAL_HOBO=V8`, `APP_ONLY_DFU_AND_UF2_VERIFIED=1`. Compare SHA-256 locally before flashing. Export mesh identity, channel settings and logger lock first; USB app-only UF2 is preferable if BLE finalization hangs. Do not erase flash. The bootloader is separate from this application; the operator-tested direct DFU procedure is documented below.

## Verified BLE OTA procedure — Seeed only

**Operator-tested December 1, 2026:** The original Seeed XIAO bootloader 0.6.1 (November 12, 2021; Board-ID `Seeed_XIAO_nRF52840_Sense`; S140 7.3.0) was upgraded to Meshtastic bootloader **2.6.1** (November 10, 2026; Board-ID `nRF52840-SeeedXiaoSense-v1`; S140 7.3.0 unchanged). After the upgrade, nRF still stalled at Connecting when starting from normal application Bluetooth mode. Sending the mesh DM `DFU` and connecting directly to `XIAO_DFU` in nRF successfully completed one OTA upload.

### One-time bootloader upgrade (matching Sense board ID only)

- Export radio configuration and confirm the board ID in `INFO_UF2.TXT` by double-pressing reset.
- For the confirmed XIAO Sense board with S140 7.3.0, use the official [bootloader 2.6.1 no-SoftDevice UF2](https://github.com/meshtastic/nRF52_Bootloader/releases/download/2.6.1/update-xiao_nrf52840_ble_sense_bootloader-2.6.1_nosd.uf2). Check the [official release](https://github.com/meshtastic/nRF52_Bootloader/releases/tag/2.6.1) for other board variants; do not cross-flash.
- Copy the bootloader UF2 to the mounted drive, allow restart, then double-press reset and confirm `INFO_UF2.TXT` reports 2.6.1 and S140 7.3.0. The TXT file is generated by the bootloader; it is not a flash file. The Factory-Erase family line does not mean an erase occurred.
- Install the custom V8 application UF2 if needed. Do not use factory-erase files. Bootloader and application upgrades are separate; normal application-only updates retain the installed bootloader.

### Preferred nRF OTA method

1. Disconnect the target Seeed from the Meshtastic phone app.
2. From another mesh radio, send the target a direct message containing exactly `DFU`.
3. Allow the target to enter its BLE bootloader; close the Meshtastic app to avoid competing connections.
4. Open nRF Device Firmware Update and select the advertising device **`XIAO_DFU`**, not the normal Meshtastic radio name.
5. Select the R3 OTA ZIP linked above (after green CI), and compare its SHA-256 against the R3 manifest. Disable high MTU if the uploader exposes that setting.
6. Start the upload and allow it to finish and the radio to restart. Reconnect in Meshtastic; send `VERSION` and verify SEEED HOBO SAFE V8, original identity/region/channels/keys, and both HOBO locks. A stock Meshtastic version string alone does not identify the custom build. Do not substitute an official stock application package.

**Validation limits:** One successful operator-reported BLE OTA upload using the direct DFU procedure is confirmed; repeated OTA cycles, retention of all settings after the update, and long-term field/power-cut reliability are not yet verified. The normal-app-to-DFU transition remains suspect; use the direct bootloader procedure rather than treating the application Bluetooth disconnect timeout as a bootloader fix. USB application-only UF2 remains the fallback. This procedure applies to Seeed XIAO only, not RAK or Heltec.

## Mill Creek setup

1. Confirm original mesh identity, region, channels, keys, and `VERSION` = SEEED HOBO SAFE V8.
2. Isolate MX2001 from MX2501 until `LOGGER` shows the correct primary, then send `LOCK`. Confirm `READ` and valid STATUS.
3. Send `LOCK MX2501 AA:BB:CC:DD:EE:FF` with the actual pH logger MAC. The secondary is journaled independently; the original lock is preserved.
4. Verify `LOGGER` and `AUTO STATUS` show both slots and their independent pointers/counts. `READ MX2001`, `READ MX2501`, `READ ALL` (two replies); plain `READ` selects primary in dual mode, legacy behavior otherwise. `UNLOCK MX2501` while primary active removes only the pH lock, then `UNLOCK` may remove primary. No `WATER READ` on Mill Creek.
5. Validate both automatic streams, manual reads, pH/temperature/mV against HOBOconnect, lock retention after reboot and full preventive cycle. Do not enable recurring dual polls until both radios and gateway are verified.

One central link rotates between the two known MACs, verifies expected model, retains per-slot RAM record pointers and bounded handover. New readings only; no historical replay. A 45-second visit and 120-second targeted request budget bound failures. Short logger intervals are best effort. Aggregate recovery health still follows valid STATUS; per-logger missing detection is visible in slot diagnostics, not a separate hardware-reset trigger. Other standalone HOBO loggers use their legacy single-link path. MX2001 automatic uses standard telemetry; pH uses PH1. Heltec V17 targeted scheduling and manual pH decoding are separate. Heltec V17 is installed and its Cloudflare polling controls support All HOBOs. Both automatic and DM watershed pH route to Neon; confirm the actual Mill Creek MX2501 MAC and received records before enabling combined polling. The current Mill Creek MAC is not verified in this document.

## V7 inherited configuration protection and limitations

### Root-cause audit and safeguards

Mill Creek stopped reporting November 30 at 09:23 MST. Last battery telemetry was 85% / 4.007 V. Owner subsequently found default name and unset region *before* attempting BLE flash. Exact trigger is not proven; no device serial log was available. Confirmed source risks: nRF52 SafeFile removes the original before writes and bypasses readback; NodeDB discarded close failures and formatted LittleFS on save retry; nRF52 corruption handler requested format on next boot; pinned Adafruit InternalFS erased seven pages on mount failure; legacy/factory install could erase /prefs.

V7 journals critical mesh protobufs (identity, security/region/config, channels, module/UI configuration) and HOBO lock/model/recovery interval in two alternating files under the existing paths with .a/.b suffixes. Header contains magic, generation, exact payload size and CRC32 covering header fields and payload. New writes only replace the inactive slot; they are read back and compared before success. An interrupted write leaves the last validated slot intact. Identical values with two valid slots do not write again. A failed or uncertain slot read prevents a write. Existing protobufs are migrated after successful decode; legacy files are retained as fallback, **not** continuously mirrored. HOBO unlock uses a saved tombstone and reports failure instead of falsely claiming it unlocked. A damaged/missing peer slot is seeded on subsequent successful mesh boot/save. Journal is bounded to 4096 bytes per critical protobuf, with no duplicate of the large node cache. Insufficient space or memory causes save failure, not formatting.

All ordinary save-retry and assertion-triggered filesystem formatting paths are suppressed for V7. A build-time patch to the pinned Adafruit framework allows automatic initialization only when every word in the seven-page filesystem is erased. Nonblank mount failure retries every 30 seconds without erasing or accessing unmounted storage. If evidence of a stored critical mesh file exists but no copy decodes, boot enters preservation mode rather than silently replacing it. Factory-install flag is forbidden at compile time; intentional administrative factory reset remains available on a bootable node.

**Limits:** the 28 KiB LittleFS is shared by both copies; total filesystem destruction, complete external erase, exhausted storage, or physical flash damage is not solved by logical redundancy. A separate raw-flash backup was deliberately not implemented: the bootloader's swap/erase boundaries are not verified and writing reserved flash could cause a worse failure. Legacy fallback may be stale after migration. Downgrade requires exporting/restoring current radio settings because V6 ignores journal files. An existing erased config cannot be reconstructed automatically. Noncritical node cache is not journaled. A permanent mount failure may require local USB recovery, and is deliberately preferable to automatic data loss. BLE final disconnect is controlled by the bootloader and is not fixed by this application-only image. One direct DFU OTA upload has been reported successful; repeated OTA and physical power-cut validation remain pending.


The V7 two-slot journal remains in use; V8 extends it to the secondary lock. Preserve exports and use a spare for power-cut and BLE testing. The separate bootloader upgrade and direct DFU procedure have one successful operator-reported OTA test; field and configuration-retention validation remain pending.
