# Seeed HOBO Safe V8 — dual HOBO monitoring with V7 persistence

**Target:** Seeed XIAO nRF52840 + Wio-SX1262 (`seeed_xiao_nrf52840_kit`). HOBO only, no ultrasonic sensor. V8 is a release candidate, not yet physically validated. It retains V7 non-destructive configuration recovery, CRC journals, and existing four-model decoder. V7 built successfully; publication failed because its verifier did not allow the Nordic manifest's harmless `dfu_version` metadata. V8 permits that field but still requires an application-only package and byte/address checks.

## Downloads (after successful build and publication)

- [V8 application USB UF2](https://raw.githubusercontent.com/canyoncountryadventure/firmware/field-self-recovery/downloads/Seeed-HOBO-Safe-v8.uf2)
- [V8 Nordic BLE OTA ZIP](https://raw.githubusercontent.com/canyoncountryadventure/firmware/field-self-recovery/downloads/Seeed-HOBO-Safe-v8-OTA.zip)
- [Build manifest, exact source and SHA-256](https://raw.githubusercontent.com/canyoncountryadventure/firmware/field-self-recovery/downloads/Seeed-HOBO-Safe-v8-BUILD.txt)
- [Build status](https://github.com/canyoncountryadventure/firmware/actions?query=branch%3ASeeed-HOBO-Safe-v8)
- [V7 recovery design](https://github.com/canyoncountryadventure/firmware/tree/Seeed-HOBO-Safe-v7)

A 404 means not published; check manifest, board, application-only verification and source before installing. The bootloader's BLE finalization issue is separate and not claimed fixed.

## Mill Creek setup

1. Confirm original mesh identity, region, channels, keys, and `VERSION` = SEEED HOBO SAFE V8.
2. Isolate MX2001 from MX2501 until `LOGGER` shows the correct primary, then send `LOCK`. Confirm `READ` and valid STATUS.
3. Send `LOCK MX2501 AA:BB:CC:DD:EE:FF` with the actual pH logger MAC. The secondary is journaled independently; the original lock is preserved.
4. Verify `LOGGER` and `AUTO STATUS` show both slots and their independent pointers/counts. `READ MX2001`, `READ MX2501`, `READ ALL` (two replies); plain `READ` selects primary in dual mode, legacy behavior otherwise. `UNLOCK MX2501` while primary active removes only the pH lock, then `UNLOCK` may remove primary. No `WATER READ` on Mill Creek.
5. Validate both automatic streams, manual reads, pH/temperature/mV against HOBOconnect, lock retention after reboot and full preventive cycle. Do not enable recurring dual polls until both radios and gateway are verified.

One central link rotates between the two known MACs, verifies expected model, retains per-slot RAM record pointers and bounded handover. New readings only; no historical replay. A 45-second visit and 120-second targeted request budget bound failures. Short logger intervals are best effort. Aggregate recovery health still follows valid STATUS; per-logger missing detection is visible in slot diagnostics, not a separate hardware-reset trigger. Other standalone HOBO loggers use their legacy single-link path. MX2001 automatic uses standard telemetry; pH uses PH1. Heltec V17 targeted scheduling and manual pH decoding are separate. pH backend must register the actual Mill Creek logger MAC (not guessed).

## V7 inherited configuration protection and limitations

## Root-cause audit and safeguards

Mill Creek stopped reporting November 30 at 09:23 MST. Last battery telemetry was 85% / 4.007 V. Owner subsequently found default name and unset region *before* attempting BLE flash. Exact trigger is not proven; no device serial log was available. Confirmed source risks: nRF52 SafeFile removes the original before writes and bypasses readback; NodeDB discarded close failures and formatted LittleFS on save retry; nRF52 corruption handler requested format on next boot; pinned Adafruit InternalFS erased seven pages on mount failure; legacy/factory install could erase /prefs.

V7 journals critical mesh protobufs (identity, security/region/config, channels, module/UI configuration) and HOBO lock/model/recovery interval in two alternating files under the existing paths with .a/.b suffixes. Header contains magic, generation, exact payload size and CRC32 covering header fields and payload. New writes only replace the inactive slot; they are read back and compared before success. An interrupted write leaves the last validated slot intact. Identical values with two valid slots do not write again. A failed or uncertain slot read prevents a write. Existing protobufs are migrated after successful decode; legacy files are retained as fallback, **not** continuously mirrored. HOBO unlock uses a saved tombstone and reports failure instead of falsely claiming it unlocked. A damaged/missing peer slot is seeded on subsequent successful mesh boot/save. Journal is bounded to 4096 bytes per critical protobuf, with no duplicate of the large node cache. Insufficient space or memory causes save failure, not formatting.

All ordinary save-retry and assertion-triggered filesystem formatting paths are suppressed for V7. A build-time patch to the pinned Adafruit framework allows automatic initialization only when every word in the seven-page filesystem is erased. Nonblank mount failure retries every 30 seconds without erasing or accessing unmounted storage. If evidence of a stored critical mesh file exists but no copy decodes, boot enters preservation mode rather than silently replacing it. Factory-install flag is forbidden at compile time; intentional administrative factory reset remains available on a bootable node.

**Limits:** the 28 KiB LittleFS is shared by both copies; total filesystem destruction, complete external erase, exhausted storage, or physical flash damage is not solved by logical redundancy. A separate raw-flash backup was deliberately not implemented: the bootloader's swap/erase boundaries are not verified and writing reserved flash could cause a worse failure. Legacy fallback may be stale after migration. Downgrade requires exporting/restoring current radio settings because V6 ignores journal files. An existing erased config cannot be reconstructed automatically. Noncritical node cache is not journaled. A permanent mount failure may require local USB recovery, and is deliberately preferable to automatic data loss. BLE final disconnect is controlled by the bootloader and is not fixed by this application-only image. No physical OTA/power-cut validation yet.


The V7 two-slot journal remains in use; V8 extends it to the secondary lock. Preserve exports and use a spare for power-cut and BLE testing. No physical validation or bootloader fix is claimed.
