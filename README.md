# Seeed Water Distance + HOBO v4

<!-- DOC_AUDIT_20261202_START -->
## Release status and version selection — December 2, 2026

Version-specific historical or specialist reference. Keep its original hardware, logger, wiring and acceptance scope; do not substitute another family's firmware. No newer validated replacement is asserted by this documentation audit.

[Complete firmware version index](https://github.com/canyoncountryadventure/firmware/blob/field-self-recovery-v2/README.md). Download links below were checked against GitHub file metadata; published links are pinned where the publication ref was available. Read the checksum/build manifest for the exact revision. Existing commands and deployment notes below apply to **this version**, and dated incident notes are historical. A build or published file does not establish field stability. Application updates and bootloader upgrades are separate; use the matching hardware's update method and preserve identity, keys and calibration.
<!-- DOC_AUDIT_20261202_END -->

> **V4 recovery hardening:** this V4 target retains the proven V3 sensor behavior and adds retained nRF52 reset/failure diagnostics, bounded BLE pairing/disconnect waits, a bounded LPCOMP readiness path, and subsystem-specific breadcrumbs before watchdog recovery. Use `DIAG`/local serial to inspect retained reset context where supported.



> **CURRENT BRANCH: Seeed-Water-Distance-HOBO-v4 — HOBO V4.** Every firmware file linked in the **V4 downloads** table below has `-v4` in its filename. The unchanged `Remote-Drone-Flashing-v2` branch hosts the **V4** compressed Scout files; its branch name is not the firmware image version. The rest of this document describes this V4 configuration (including inherited V2 safeguards).

## V4 downloads — use the file for this exact station

| File | Purpose | Link |
|---|---|---|
| `Seeed-Water-Distance-HOBO-v4.uf2` | **V4 field radio** — normal USB UF2, for the Seeed XIAO nRF52840 node | [Download V4 target UF2](https://raw.githubusercontent.com/canyoncountryadventure/firmware/3085b7a181f3b8730a66f20ce2217fc4df0ecca4/downloads/Seeed-Water-Distance-HOBO-v4.uf2) |
| `Seeed-Water-Distance-HOBO-v4-OTA.zip` | **V4 field radio** — BLE OTA update package (not a UF2) | [Download V4 target OTA ZIP](https://raw.githubusercontent.com/canyoncountryadventure/firmware/3085b7a181f3b8730a66f20ce2217fc4df0ecca4/downloads/Seeed-Water-Distance-HOBO-v4-OTA.zip) |
| `Drone-Seeed-Water-Distance-HOBO-v4.uf2` | **V4 drone Scout** — flash ONLY onto the *separate RAK4631 carried by the drone*, never onto the field node | [Download matching V4 drone Scout UF2](https://raw.githubusercontent.com/canyoncountryadventure/firmware/636b8243ffb2e3c70a0bd7d1cb2309f6fbd29352/downloads/Drone-Seeed-Water-Distance-HOBO-v4.uf2) |
| `Seeed-Water-Distance-HOBO-v4-BUILD.txt` | Target build commit and checksums | [View V4 build manifest](https://github.com/canyoncountryadventure/firmware/blob/field-self-recovery/downloads/Seeed-Water-Distance-HOBO-v4-BUILD.txt) |
| `Drone-Seeed-Water-Distance-HOBO-v4.uf2.txt` | Scout's embedded target branch, target commit, and checksum | [View V4 Scout manifest](https://github.com/canyoncountryadventure/firmware/blob/Remote-Drone-Flashing-v2/downloads/Drone-Seeed-Water-Distance-HOBO-v4.uf2.txt) |

**Before a remote update:** compare the target commit in the Scout manifest with the target build manifest. If these differ, use a fresh matching Scout image; do not assume different builds are paired. For USB updates, use the normal target UF2, **not** the `Drone-` UF2.

**V4 operating behavior:** `STATUS` checks the HOBO logger write pointer on a **30-second** healthy-link cadence. The HOBO's internal logging interval is unchanged; automatic mesh telemetry is sent only on a confirmed new record. A manual `READ` remains independent. V4 inherits non-destructive field recovery and the target's existing `DFU` command.

**Source:** [Seeed-Water-Distance-HOBO-v4](https://github.com/canyoncountryadventure/firmware/tree/Seeed-Water-Distance-HOBO-v4) · **V4 target build:** [GitHub Actions](https://github.com/canyoncountryadventure/firmware/actions/workflows/build_hobo_v4.yml?query=branch%3ASeeed-Water-Distance-HOBO-v4) · **V4 matching Scout build:** [GitHub Actions](https://github.com/canyoncountryadventure/firmware/actions/workflows/build_hobo_v4_drone_catalog.yml).

---

> **HOBO V4 (retaining Field-Recovery v2 safeguards):** hardened SX1262 recovery, dual nRF52 watchdog channels, missed RX/TX IRQ polling, guarded AGC calibration, radio power-cycle recovery, flash-safe reboot, 12-hour burn-in reboot, and increased nRF52/BLE task stacks. Sensor behavior from Seeed-Water-Distance-HOBO-v1 is retained.



Production combined firmware for **Seeed XIAO nRF52840 + Wio-SX1262** field nodes that must do both:

- ultrasonic water-level / stage monitoring, and
- BLE collection from supported HOBO MX loggers.

**Branch:** `Seeed-Water-Distance-HOBO-v4`

This branch is built from the current **Seeed Water Distance v1** firmware and then adds the proven HOBO reader/recovery stack. It replaces the older combined distance/HOBO builds.

## Scope

Water side:

- DFRobot SEN0313 / A01NYUB — default
- DFRobot SEN0311 / A02YYUW
- DFRobot SEN0590
- permanent water mode
- fresh-frame distance reads
- stage calibration with automatic lock
- configurable report interval
- redundant A/B persistent config with sequence, CRC32, exact-size checking, truncation before overwrite, and read-back verification
- water telemetry on Meshtastic channel 0

HOBO side:

- MX2001
- MX2201
- MX2203
- BLE scanning/collection using the existing universal HOBO reader
- HOBO diagnostics plus automatic BLE link recovery owned by the HOBO telemetry state machine

Trail-counter logic is intentionally excluded.

## Recovery ownership

The combined build uses **one node-recovery command/diagnostic module**: the HOBO self-recovery module. The standalone distance recovery supervisor is not instantiated. BLE scanner/link lifecycle remains owned by the HOBO telemetry state machine, which handles connection timeouts and repeated STATUS/NEWREAD failures. This avoids competing BLE owners and duplicate reboot command handlers while retaining the independent Field-Recovery v2 watchdog escalation path.

Water configuration persistence remains handled by the Water Distance v1 module.

## Water field setup

Use a second Meshtastic node to DM the field node:

```text
WATER STATUS
WATER RAW
WATER VERIFY
WATER INTERVAL 1H
WATER CAL STAGE 1.42FT
WATER CAL STATUS
WATER TELEMETRY NOW
```

Replace `1.42FT` with the independently measured stage at the site. The explicit `WATER` prefix is recommended in this combined build so water commands are unmistakable.

After calibration, completely remove power, reconnect it, then verify:

```text
WATER STATUS
WATER CAL STATUS
WATER READ
```

To discard a bench/test calibration before deployment:

```text
WATER CAL RESET CONFIRM
```

This clears only water calibration; sensor selection and reporting interval are preserved.

## Seeed A01NYUB wiring

```text
A01NYUB red   -> 3V4
A01NYUB black -> GND
A01NYUB green -> XIAO D7 / UART RX
A01NYUB blue  -> leave floating for stabilized output
```

Wio-SX1262 uses D4/D5. Water UART remains on D6/D7 with sensor TX connected to D7.

## Water persistence

Water settings are stored in redundant A/B flash records. The inactive slot is rewound and truncated before each write, then the complete record is re-opened and verified before it becomes active. The previous valid slot remains the fallback until verification succeeds.

Normal battery loss, solar shutdown, reboot, watchdog reset, or ordinary non-destructive firmware updates do not intentionally erase water calibration, interval, Meshtastic identity, channels, keys, or NodeDB.

## A01NYUB power note

A01NYUB ranges continuously while powered, so its blue LED keeps blinking even when water telemetry is hourly. Actual sensor sleep requires hardware power gating with a load switch or high-side MOSFET.

## Useful DM commands

Send bare `HELP` for the complete six-message station command reference. Send `WATER HELP` for the complete four-message water-only reference. Bare `READ` is the **HOBO** read; water commands are deliberately prefixed with `WATER` so the two sensor systems cannot collide.

### Water side

| Command | What it does |
|---|---|
| `WATER` | Alias for `WATER HELP`. |
| `WATER HELP` | Lists every supported water command in four numbered messages. |
| `WATER STATUS` | Reports water sensor, interval, calibration, and readiness. |
| `WATER CHECK` | Runs the water readiness/status check. |
| `WATER INSTALL` | Runs the same installation/readiness status check. |
| `WATER SENSOR` | Shows configured and active distance-sensor drivers. |
| `WATER SENSOR AUTO` | Automatically tries supported distance-sensor drivers. |
| `WATER SENSOR SEN0590` | Selects the SEN0590 I2C driver. |
| `WATER SENSOR SEN0311` | Selects the SEN0311 UART driver. |
| `WATER SENSOR A02YYUW` | Alias for the SEN0311/A02YYUW UART driver. |
| `WATER SENSOR SEN0313` | Selects the SEN0313 UART driver. |
| `WATER SENSOR A01NYUB` | Alias for the SEN0313/A01NYUB UART driver. |
| `WATER READ` | Takes a fresh water-distance reading and reports stage if calibrated. |
| `WATER RAW` | Returns raw distance without stage conversion. |
| `WATER VERIFY` | Takes multiple fresh readings and reports median/range/spread. |
| `WATER INTERVAL 1H` | Saves the automatic water-report interval; duration units are accepted by the parser. |
| `WATER CAL STATUS` | Shows saved water calibration and lock state. |
| `WATER CAL STAGE 1.42FT` | Calibrates stage from a known field measurement. |
| `WATER CAL LOCK` | Locks an existing water calibration. |
| `WATER CAL UNLOCK` | Requests calibration unlock and returns the confirmation command. |
| `WATER CAL UNLOCK CONFIRM` | Unlocks calibration without erasing it. |
| `WATER CAL RESET` | Requests calibration reset and returns the confirmation command. |
| `WATER CAL RESET CONFIRM` | Clears only the water calibration. |
| `WATER RESET WATER` | Requests a water-subsystem reset and returns the confirmation command. |
| `WATER RESET WATER CONFIRM` | Resets water settings to defaults without factory-resetting Meshtastic. |
| `WATER TELEMETRY NOW` | Immediately queues a fresh water telemetry packet. |
| `WATER MODE` | Reports that this image is permanently water-only; it does not change mode. |

### HOBO / system / recovery side

| Command | What it does |
|---|---|
| `HELP` | Lists **all** HOBO, system, recovery, DFU, and water commands in six numbered messages. |
| `READ` | Requests an immediate fresh HOBO reading without consuming the automatic pointer. |
| `LOGGER` | Shows HOBO model, MAC, BLE RSSI, logging interval, target, and lock state. |
| `LOCK` / `UNLOCK` | Saves or clears the persistent HOBO assignment. |
| `AUTO` | Reports pointer-gated automatic HOBO state. |
| `STATUS` / `HEALTH` | Reports overall self-recovery health. |
| `BLE` | Reports HOBO BLE/scanner state. |
| `POWER` / `BATTERY` | Reports battery/power status. |
| `STATS` | Reports recovery counters and reset/boot information. |
| `NODES` | Reports the current Meshtastic NodeDB count. |
| `UPTIME` | Reports node uptime. |
| `VERSION` | Reports V4 firmware identity/platform. |
| `WATCHDOG` | Reports watchdog state. |
| `PING` / `WAKE` | Quick end-to-end DM/liveness checks. |
| `SCAN` | Legacy diagnostic command; V4 recovery owns BLE scanning automatically. |
| `RECONNECT` | Legacy diagnostic command; V4 recovery owns HOBO link recovery automatically. |
| `RECOVER` / `REBOOT` | Performs the safe non-destructive recovery reboot. |
| `DFU` | Arms the target for the matched drone/BLE DFU workflow. |

Commands are case-insensitive. A leading `/` is optional where supported.

## Build and flashing

Meshtastic base remains pinned to the validated **2.7.26** baseline.

Use normal Seeed UF2 or BLE DFU packages for routine updates. **Do not use factory-erase images for normal upgrades.**

A successful compile is required, but field deployment still requires real sensor, HOBO BLE, calibration-persistence, telemetry, and recovery testing on the actual assembled node.


## Drone flashing

This build includes a direct-message `DFU` hook for remote drone updates.

- Send the field node a direct mesh message: `DFU`.
- The target persists and verifies the requester/build callback marker.
- It quiesces flash state, safely disables the active SoftDevice, sets `GPREGRET=0xA8`, and resets into the XIAO nRF52840 BLE OTA bootloader.
- Meshtastic's OTAFIX bootloader advertises XIAO OTA mode as `XIAO_DFU`; older compatible Adafruit bootloaders may use a generic DFU name. The drone Scout keys on the Legacy DFU service UUID rather than the advertising name.
- Flash the separate drone RAK4631 with the matching `Drone-Seeed-Water-Distance-HOBO-v4.uf2` from the `Remote-Drone-Flashing-v2` branch.
- After the update, the Seeed target boots Meshtastic and sends the stored requester an update-result callback.

The field target still uses the normal `Seeed-Water-Distance-HOBO-v4.uf2` or `Seeed-Water-Distance-HOBO-v4-OTA.zip`. The `Drone-*.uf2` goes only on the separate RAK4631 Scout carried by the drone.
