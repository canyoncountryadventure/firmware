# RAK-HOBO-Safe-v7 — four-model HOBO Safe release candidate

<!-- DOC_AUDIT_20261202_START -->
## Release status and version selection — December 2, 2026

Published corrected R2 HOBO-only RAK build; one assigned logger, not V11's dual-slot water-distance application. Confirm MAC_CALLBACK_FIX=R2 in its manifest. Physical acceptance of this exact build remains pending.

[Complete firmware version index](https://github.com/canyoncountryadventure/firmware/blob/field-self-recovery-v2/README.md). Download links below were checked against GitHub file metadata; published links are pinned where the publication ref was available. Read the checksum/build manifest for the exact revision. Existing commands and deployment notes below apply to **this version**, and dated incident notes are historical. A build or published file does not establish field stability. Application updates and bootloader upgrades are separate; use the matching hardware's update method and preserve identity, keys and calibration.
<!-- DOC_AUDIT_20261202_END -->

**Target:** RAK4631 / RAK19007 (`rak4631`). **Scope:** HOBO BLE logger firmware only. No ultrasonic/water-distance drivers or configuration added. Meshtastic baseline 2.7.26. Previous branches retained. Published corrected R2; CI passed. Hardware acceptance of this specific HOBO-only build remains pending. Not the dual-logger water-distance V11 image.

## December 1 MAC callback correction (R2)

Water Distance V11's dual-logger bug was a secondary MX2501 callback incorrectly checked against the primary MX2001 MAC. This HOBO-only branch supports one connected logger at a time; the saved lock is model-independent. Scanner and callback now both check that same target, rejected attempts release their state and request a new bounded acquisition, and unrelated callbacks cannot clear an adopted link. No dual-slot behavior or distance code imported.

If replacing an MX2001 with an MX2501 on a previously locked radio, send `UNLOCK`, isolate the new logger, use `LOGGER` to confirm MX2501 and its MAC, then `LOCK` and `READ`. Upgrading does not automatically erase a legitimate old lock. If both loggers need concurrent monitoring on one radio, use the dedicated dual-logger water-distance branch instead; this build does not rotate between two MACs.

The actual callback admission prefix is compiled and tested against mocked BLE hardware for four distinct MACs, mismatches, unlocked discovery, expired attempts and stale handles. Hardware testing remains required. The download filenames stay the same; the corrected manifest must contain `MAC_CALLBACK_FIX=R2` and match the latest correction commit. Do not flash an older package lacking this marker.

## Selecting the correct RAK image

For two assigned loggers (MX2001 and MX2501), use the [dual-HOBO V11 corrected reference](https://github.com/canyoncountryadventure/firmware/tree/RAK-Water-Distance-HOBO-v11) or [V12 with persistent WATER OFF](https://github.com/canyoncountryadventure/firmware/tree/RAK-Water-Distance-HOBO-v12), subject to their documented physical acceptance limits. Safe V7 R2 remains the **single-logger** HOBO-only application; it has no ultrasonic or dual-slot command support. Check `VERSION`, `LOGGER`, `READ`, `AUTO STATUS`, `WATCHDOG` and `DIAG` before field use. Do not infer a second logger works from a successful single read.

## Supported loggers

| Model | Manual READ | Automatic report on new logger record |
|---|---|---|
| MX2001 | Level (ft), temperature | Standard TELEMETRY_APP environmental distance in mm and temperature in C |
| MX2201 | Temperature | Standard TELEMETRY_APP temperature |
| MX2203 | Temperature | Standard TELEMETRY_APP temperature |
| MX2501 | pH, temperature, electrode mV | PH1 private packet (pH, temperature C, mV, MAC, sequence) |

These are the four models validated or targeted by this project's universal bridge, not every commercial HOBO product. No support is claimed for unrelated MX models.

## Downloads — verify the build manifest before flashing

- [USB UF2](https://raw.githubusercontent.com/canyoncountryadventure/firmware/70c6d1efcdfa5d069e6069581ad95a9bd47ce08a/downloads/RAK-HOBO-Safe-v7-2026-12-01.uf2)
- [Nordic BLE DFU OTA ZIP](https://raw.githubusercontent.com/canyoncountryadventure/firmware/70c6d1efcdfa5d069e6069581ad95a9bd47ce08a/downloads/RAK-HOBO-Safe-v7-2026-12-01-OTA.zip)
- [Build manifest and SHA-256](https://raw.githubusercontent.com/canyoncountryadventure/firmware/70c6d1efcdfa5d069e6069581ad95a9bd47ce08a/downloads/RAK-HOBO-Safe-v7-2026-12-01-BUILD.txt)
- [Passing R2 CI run](https://github.com/canyoncountryadventure/firmware/actions/runs/46741770827)
- [Rollback and complete legacy recovery reference](https://github.com/canyoncountryadventure/firmware/tree/RAK-HOBO-Safe-v6)

Published manifest confirms source `f15f443fb3b40288c2e7d3b71d0ecbaf530db3eb` and `MAC_CALLBACK_FIX=R2`. UF2: 1,581,568 bytes; OTA ZIP: 791,549 bytes. Links pinned to the download catalog commit. Confirm manifest COMMIT and SHA-256, use the correct board's app-only firmware, do not erase flash or unzip the OTA ZIP. Use the USB bootloader for UF2 or the intact Nordic ZIP for BLE DFU. Drone Scout firmware is a separate build; do not flash it on a field node. Existing radio identity, channel keys, logger lock and saved recovery interval are intended to persist.

## What's changed

- Adds or retains the physically captured MX2501 GATT decode from RAK V6. Recognizes advertised MX2500/MX2501 or the observed Onset manufacturer signature and caches the positively identified model per BLE address. A known MX2501 is never decoded as MX2001 stage.
- Two-fragment NEWREAD64 collection resets per request; orphaned, malformed, late (>2 seconds), incomplete and invalid pH frames do not produce reports. Captured pH float and temperature/mV conversions retained. Fourth channel is not interpreted as battery. No invented pH.
- Preserves each board's existing recovery state machine, 15-minute no-STATUS BLE reset, one guarded watchdog reset after five further minutes without valid STATUS, configurable repeat BLE-only reset (default 120 min), 12-hour preventive node reboot with existing stagger and grace, and ordinary radio watchdog. Legacy logger telemetry path is unchanged.
- Uses the RAK V6 manual-read-confirmed implementation and retains its RAK handshake-awake and recovery behavior.
- Logger interval is controlled in HOBOconnect. Automatic reports require a new STATUS record pointer; MX2501 intervals under 60 sec poll at half interval; legacy cadence remains as in base. No historical replay or guarantee that every record is transmitted during a disconnect.
- PH1 is a 23-byte PRIVATE_APP packet: ASCII PH, version 1, pH/temperature C/mV float32 BE, human-order MAC, boot-local uint16 BE sequence. Manual text output is separate. Heltec V17 supports PH1 and watershed MX2501 ingest; verify the specific station's authorized route and actual received data separately. This RAK build does not include Seeed V7/V8 preference journaling. This build does not modify gateway, database, dashboard, or any field device.

## Install and test

Configure the intended logger with HOBOconnect, calibrate pH per manufacturer, enable appropriate BLE availability, disconnect HOBOconnect, place the radio near only the desired logger, then send these DMs individually:
```
VERSION
LOGGER
LOCK
READ
AUTO STATUS
BLE DIAG
BLE RESET STATUS
```
Use `UNLOCK` only to change loggers. `HOBO RESTART` restarts BLE only; `BLE RESET AUTO 120` sets persistent repeat recovery; `BLE RESET AUTO OFF` disables scheduled BLE-only recovery, not watchdog or preventive reboot. `WATCHDOG`, `STATS`, `REBOOT` and normal DFU commands remain inherited. See rollback link for details.

**Field acceptance:** confirm correct VERSION, logger model/MAC, repeated READ against HOBOconnect (pH 4/7/10 and temperature), advancing AUTO STATUS counters and actual received PH1, legacy MX2001/2201/2203 reports, lock across reboot, recovery after deliberate disconnect, battery and a full preventive reboot cycle. Test one accessible spare radio of each platform first. The RAK V6 physical manual read near pH 4 is documented; Full automatic delivery from this particular RAK Safe V7 build remains unverified. CI tests are not proof of field reliability.

[Physical GATT capture and transfer equations](docs/mx2501-first-gatt-capture.md) · [RAK V6 research and bench evidence](https://github.com/canyoncountryadventure/firmware/tree/RAK-HOBO-Safe-v6).
