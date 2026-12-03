# Seeed HOBO Safe V7 — persistent-configuration recovery

<!-- DOC_AUDIT_20261202_START -->
## Release status and version selection — December 2, 2026

Configuration-recovery source/reference. Application compiled, but V7 publication failed package metadata verification; the three old V7 download targets do not exist. Use the published original V8 application and its manifest for the documented successor.

[Complete firmware version index](https://github.com/canyoncountryadventure/firmware/blob/field-self-recovery-v2/README.md). Download links below were checked against GitHub file metadata; published links are pinned where the publication ref was available. Read the checksum/build manifest for the exact revision. Existing commands and deployment notes below apply to **this version**, and dated incident notes are historical. A build or published file does not establish field stability. Application updates and bootloader upgrades are separate; use the matching hardware's update method and preserve identity, keys and calibration.
<!-- DOC_AUDIT_20261202_END -->

**Target:** Seeed XIAO nRF52840 + Wio-SX1262, Meshtastic `seeed_xiao_nrf52840_kit`. Based on V6 R2. **Release candidate; field acceptance pending.** All four HOBO models and existing BLE recovery behavior are retained. No distance sensor changes. No change to RAK or Heltec.

## Downloads (only after successful V7 CI)

- V7 application-only USB UF2 — unpublished (no download)
- V7 application-only Nordic BLE OTA ZIP — unpublished (no download)
- Build manifest, exact source and SHA-256 — unpublished (no download)
- [V7 build status](https://github.com/canyoncountryadventure/firmware/actions?query=branch%3ASeeed-HOBO-Safe-v7)
- [V6 rollback/reference](https://github.com/canyoncountryadventure/firmware/tree/Seeed-HOBO-Safe-v6)

A 404 means not published. Confirm manifest `PREFS_JOURNAL=V7`, source and SHA before installation. Keep the ZIP intact. No factory erase, no bootloader replacement, no merged image. Do not confuse field node and drone Scout artifacts.

## Root-cause audit and safeguards

Mill Creek stopped reporting November 30 at 09:23 MST. Last battery telemetry was 85% / 4.007 V. Owner subsequently found default name and unset region *before* attempting BLE flash. Exact trigger is not proven; no device serial log was available. Confirmed source risks: nRF52 SafeFile removes the original before writes and bypasses readback; NodeDB discarded close failures and formatted LittleFS on save retry; nRF52 corruption handler requested format on next boot; pinned Adafruit InternalFS erased seven pages on mount failure; legacy/factory install could erase /prefs.

V7 journals critical mesh protobufs (identity, security/region/config, channels, module/UI configuration) and HOBO lock/model/recovery interval in two alternating files under the existing paths with .a/.b suffixes. Header contains magic, generation, exact payload size and CRC32 covering header fields and payload. New writes only replace the inactive slot; they are read back and compared before success. An interrupted write leaves the last validated slot intact. Identical values with two valid slots do not write again. A failed or uncertain slot read prevents a write. Existing protobufs are migrated after successful decode; legacy files are retained as fallback, **not** continuously mirrored. HOBO unlock uses a saved tombstone and reports failure instead of falsely claiming it unlocked. A damaged/missing peer slot is seeded on subsequent successful mesh boot/save. Journal is bounded to 4096 bytes per critical protobuf, with no duplicate of the large node cache. Insufficient space or memory causes save failure, not formatting.

All ordinary save-retry and assertion-triggered filesystem formatting paths are suppressed for V7. A build-time patch to the pinned Adafruit framework allows automatic initialization only when every word in the seven-page filesystem is erased. Nonblank mount failure retries every 30 seconds without erasing or accessing unmounted storage. If evidence of a stored critical mesh file exists but no copy decodes, boot enters preservation mode rather than silently replacing it. Factory-install flag is forbidden at compile time; intentional administrative factory reset remains available on a bootable node.

**Limits:** the 28 KiB LittleFS is shared by both copies; total filesystem destruction, complete external erase, exhausted storage, or physical flash damage is not solved by logical redundancy. A separate raw-flash backup was deliberately not implemented: the bootloader's swap/erase boundaries are not verified and writing reserved flash could cause a worse failure. Legacy fallback may be stale after migration. Downgrade requires exporting/restoring current radio settings because V6 ignores journal files. An existing erased config cannot be reconstructed automatically. Noncritical node cache is not journaled. A permanent mount failure may require local USB recovery, and is deliberately preferable to automatic data loss. BLE final disconnect is controlled by the bootloader and is not fixed by this application-only image. No physical OTA/power-cut validation yet.

## Installation and field acceptance

1. Export channel/config backup before updating; record exact node ID, name, region, keys (securely), logger MAC and recovery interval.
2. Use an accessible spare first; do not update unattended nodes until field tests pass. If BLE DFU hangs after transfer, inspect bootloader/app version over USB; use normal application UF2 via double-reset bootloader rather than a factory erase.
3. Verify `VERSION` returns SEEED HOBO SAFE V7; verify mesh name/region/channels, keys, `LOGGER`, `READ`, `AUTO STATUS`, `BLE RESET STATUS`, and receipt in gateway/database.
4. Run full power cycle, watchdog and 12-hour preventive reset; verify identical settings. Exercise configuration changes and interrupted writes on a spare, including simulated nonblank mount failure. Check storage free space and BLE behavior. Only then promote to field-stable.
5. If storage preservation mode occurs, use USB serial/bootloader for diagnosis; do not run a factory erase until an export or recovery attempt is made.

## HOBO operation

Supported: MX2001 (level/temp), MX2201/MX2203 (temperature), MX2501 (pH, water temp, mV). One connected logger per radio; no dual-logger rotation. Standard legacy telemetry and PH1 retained. Commands: `VERSION`, `LOGGER`, `LOCK`, `UNLOCK`, `READ`, `AUTO STATUS`, `BLE DIAG`, `BLE RESET STATUS`, `BLE RESET AUTO 120`, `REBOOT`, `DFU`. For sensor-specific details, see [V6 documentation](https://github.com/canyoncountryadventure/firmware/tree/Seeed-HOBO-Safe-v6).

## Build gate

Existing HOBO and BLE callback regression tests, host journal fault injection at every byte boundary of a simulated interrupted write, corruption and read failures, then actual Seeed firmware compilation. Publication requires app-only Nordic ZIP manifest and matching UF2 data, restricted to 0x27000–0xECFFF (filesystem begins 0xED000). Host tests do not prove flash-driver or physical power-loss behavior.
