# RAK Soil Moisture + HOBO v4

<!-- DOC_AUDIT_20261202_START -->
## Release status and version selection — December 2, 2026

Version-specific historical or specialist reference. Keep its original hardware, logger, wiring and acceptance scope; do not substitute another family's firmware. No newer validated replacement is asserted by this documentation audit.

[Complete firmware version index](https://github.com/canyoncountryadventure/firmware/blob/field-self-recovery-v2/README.md). Download links below were checked against GitHub file metadata; published links are pinned where the publication ref was available. Read the checksum/build manifest for the exact revision. Existing commands and deployment notes below apply to **this version**, and dated incident notes are historical. A build or published file does not establish field stability. Application updates and bootloader upgrades are separate; use the matching hardware's update method and preserve identity, keys and calibration.
<!-- DOC_AUDIT_20261202_END -->

> **V4 recovery hardening:** this V4 target retains the proven V3 sensor behavior and adds retained nRF52 reset/failure diagnostics, bounded BLE pairing/disconnect waits, a bounded LPCOMP readiness path, and subsystem-specific breadcrumbs before watchdog recovery. Use `DIAG`/local serial to inspect retained reset context where supported.



> **CURRENT BRANCH: RAK-Soil-Moisture-HOBO-v4 — HOBO V4.** Every firmware file linked in the **V4 downloads** table below has `-v4` in its filename. The unchanged `Remote-Drone-Flashing-v2` branch hosts the **V4** compressed Scout files; its branch name is not the firmware image version. The rest of this document describes this V4 configuration (including inherited V2 safeguards).

## V4 downloads — use the file for this exact station

| File | Purpose | Link |
|---|---|---|
| `RAK-Soil-Moisture-HOBO-v4.uf2` | **V4 field radio** — normal USB UF2, for the RAK4631 node | [Download V4 target UF2](https://raw.githubusercontent.com/canyoncountryadventure/firmware/3085b7a181f3b8730a66f20ce2217fc4df0ecca4/downloads/RAK-Soil-Moisture-HOBO-v4.uf2) |
| `RAK-Soil-Moisture-HOBO-v4-OTA.zip` | **V4 field radio** — BLE OTA update package (not a UF2) | [Download V4 target OTA ZIP](https://raw.githubusercontent.com/canyoncountryadventure/firmware/3085b7a181f3b8730a66f20ce2217fc4df0ecca4/downloads/RAK-Soil-Moisture-HOBO-v4-OTA.zip) |
| `Drone-RAK-Soil-Moisture-HOBO-v4.uf2` | **V4 drone Scout** — flash ONLY onto the *separate RAK4631 carried by the drone*, never onto the field node | [Download matching V4 drone Scout UF2](https://raw.githubusercontent.com/canyoncountryadventure/firmware/636b8243ffb2e3c70a0bd7d1cb2309f6fbd29352/downloads/Drone-RAK-Soil-Moisture-HOBO-v4.uf2) |
| `RAK-Soil-Moisture-HOBO-v4-BUILD.txt` | Target build commit and checksums | [View V4 build manifest](https://github.com/canyoncountryadventure/firmware/blob/field-self-recovery/downloads/RAK-Soil-Moisture-HOBO-v4-BUILD.txt) |
| `Drone-RAK-Soil-Moisture-HOBO-v4.uf2.txt` | Scout's embedded target branch, target commit, and checksum | [View V4 Scout manifest](https://github.com/canyoncountryadventure/firmware/blob/Remote-Drone-Flashing-v2/downloads/Drone-RAK-Soil-Moisture-HOBO-v4.uf2.txt) |

**Before a remote update:** compare the target commit in the Scout manifest with the target build manifest. If these differ, use a fresh matching Scout image; do not assume different builds are paired. For USB updates, use the normal target UF2, **not** the `Drone-` UF2.

**V4 operating behavior:** `STATUS` checks the HOBO logger write pointer on a **30-second** healthy-link cadence. The HOBO's internal logging interval is unchanged; automatic mesh telemetry is sent only on a confirmed new record. A manual `READ` remains independent. V4 inherits non-destructive field recovery and the target's existing `DFU` command.

**Source:** [RAK-Soil-Moisture-HOBO-v4](https://github.com/canyoncountryadventure/firmware/tree/RAK-Soil-Moisture-HOBO-v4) · **V4 target build:** [GitHub Actions](https://github.com/canyoncountryadventure/firmware/actions/workflows/build_hobo_v4.yml?query=branch%3ARAK-Soil-Moisture-HOBO-v4) · **V4 matching Scout build:** [GitHub Actions](https://github.com/canyoncountryadventure/firmware/actions/workflows/build_hobo_v4_drone_catalog.yml).

---

> **HOBO V4 (retaining Field-Recovery v2 safeguards):** hardened SX1262 recovery, dual nRF52 watchdog channels, missed RX/TX IRQ polling, guarded AGC calibration, radio rail power-cycle recovery, flash-safe reboot, 12-hour burn-in reboot, and increased nRF52/BLE task stacks. Sensor behavior from RAK-Soil-Moisture-HOBO-v1 is retained.



Production field firmware for **RAK4631 + RAK19007** stations using a **DFRobot SEN0308 waterproof capacitive soil-moisture sensor** and optional **Onset HOBO MX-series BLE temperature/water-level loggers**.

**Branch:** `RAK-Soil-Moisture-HOBO-v4`

**Supported HOBO loggers:** MX2001, MX2201, MX2203.

This build combines the proven HOBO next-record telemetry path, SEN0308 analog soil moisture, direct-message diagnostics, raw-data preservation, non-destructive self-recovery, and nRF52840 watchdog protection for unattended stations.

## Download and project links

| Item | Link |
|---|---|
| **USB firmware (UF2)** | **[Download RAK-Soil-Moisture-HOBO-v4.uf2](https://raw.githubusercontent.com/canyoncountryadventure/firmware/3085b7a181f3b8730a66f20ce2217fc4df0ecca4/downloads/RAK-Soil-Moisture-HOBO-v4.uf2)** |
| **BLE DFU firmware (ZIP)** | **[Download RAK-Soil-Moisture-HOBO-v4-OTA.zip](https://raw.githubusercontent.com/canyoncountryadventure/firmware/3085b7a181f3b8730a66f20ce2217fc4df0ecca4/downloads/RAK-Soil-Moisture-HOBO-v4-OTA.zip)** |
| Source branch | [RAK-Soil-Moisture-HOBO-v4](https://github.com/canyoncountryadventure/firmware/tree/RAK-Soil-Moisture-HOBO-v4) |
| Build workflow runs | [Build RAK Soil Moisture HOBO v4](https://github.com/canyoncountryadventure/firmware/actions/workflows/build_hobo_v4.yml?query=branch%3ARAK-Soil-Moisture-HOBO-v4) |
| Workflow source | [build_soil_moisture_hobo_rak4631.yml](.github/workflows/build_soil_moisture_hobo_rak4631.yml) |
| Soil module source | [SEN0308SoilMoisture.cpp](src/modules/Telemetry/SoilMoisture/SEN0308SoilMoisture.cpp) |

The UF2 and OTA ZIP are built from this branch and then published as stable downloads on the repository's default `field-self-recovery` branch.

## Fast start

1. Seat the RAK4631 firmly in the RAK19007 and attach the LoRa and BLE antennas.
2. Wire the SEN0308 exactly as shown below. Use `VDD`, **not `VBAT`**.
3. Flash the UF2 over USB or the unopened OTA ZIP through BLE DFU.
4. Configure the normal Meshtastic region, LoRa preset, frequency slot, channel and keys.
5. Direct-message `SOIL READ`, then `SOIL STATUS` and `SOIL TX`.
6. If using a HOBO logger, run `LOGGER`, `LOCK`, reboot, and run `LOGGER` again.
7. Confirm at least one automatic soil packet and one real next-record HOBO packet reach the intended receiver/dashboard before deployment.

## Hardware

### Soil sensor wiring — RAK19007

| SEN0308 lead | RAK19007 | Purpose |
|---|---|---|
| Red | `VDD` | 3.3 V power |
| Yellow | `AIN1` | Analog soil signal |
| Black | `GND` | Ground |
| Black | `GND` | Ground; both black leads are common |

RAK19007 `AIN1` maps to RAK4631 **A1 / P0.31 / AIN7**.

The RAK variant enables the WisBlock 3.3-V rail during startup, so the SEN0308 can be powered directly from `VDD`.

Do not connect the SEN0308 red lead to `BAT`/`VBAT`. `BAT` is the raw single-cell LiPo rail; `VDD` is the regulated 3.3-V sensor rail.

## Flashing

### USB — recommended and recovery method

1. Download the **UF2** above.
2. Connect USB-C to the RAK19007.
3. Double-press reset to expose the RAK4631 bootloader drive.
4. Copy the UF2 onto that drive.
5. Let the drive disconnect and the application reboot.

### Android BLE DFU

1. Download the **OTA ZIP** above to the phone. **Do not unzip it.**
2. Open Nordic **nRF Connect** and connect to the RAK4631.
3. Tap **DFU** in the upper-right corner.
4. Choose **Distribution packet (ZIP)** and select `RAK-Soil-Moisture-HOBO-v4-OTA.zip`.
5. Let validation, activation and reboot finish, then reconnect in Meshtastic and send `VERSION` and `SOIL STATUS`.

The UF2 is USB-only. The OTA ZIP is BLE-only. If a legacy BLE update reaches 100% but stalls during validation/activation, stop retrying and recover with the UF2 over USB. Routine updates should not use a factory-erase image.

## Soil field calibration

The active V4 field calibration is based on **real soil behavior**, not the sensor's open-air/water electrical extremes.

| Observed condition | ADC10 |
|---|---:|
| Soaked soil | **350** |
| Wet soil | **450** |
| Good mid-range moisture | **578** |
| Edge of moist / getting dry | **668** |
| Lawn needs watering | **730** |
| Bone-dry soil | **800** |
| Dry air bench extreme | ~928 |
| Water bench extreme | ~0 |

The firmware percentage scale intentionally uses the **soil endpoints**:

- **100% moisture = ADC10 350**
- **0% moisture = ADC10 800**
- Higher ADC = drier
- Lower ADC = wetter
- ADC values below 350 clamp to 100%; values above 800 clamp to 0%.

Conversion:

```text
moisture_percent = clamp((800 - ADC10) / (800 - 350) * 100, 0, 100)
```

Field-condition labels used in DM replies:

| ADC10 range | DM condition |
|---:|---|
| <= 425 | **SOAKED** |
| 426–525 | **WET** |
| 526–625 | **GOOD** |
| 626–690 | **GETTING DRY** |
| 691–750 | **WATER SOON** |
| > 750 | **DRY/VERY DRY** |

The firmware averages **20 analog samples** separated by **10 ms** before calculating moisture.

The dry-air (~928) and water (~0) readings are retained as useful electrical checks, but they are deliberately excluded from the displayed soil-moisture percentage because they are not realistic soil endpoints.

The reported percentage is a field-calibrated moisture index, **not laboratory volumetric water content**. Preserve and use `ADC10` when comparing sites or refining calibration.

## Soil telemetry

The node automatically samples and transmits soil moisture **once per hour** after the initial startup delay.

Each automatic soil reading produces:

1. A normal Meshtastic `TELEMETRY_APP` environment packet using the standard `soil_moisture` field, so ordinary Meshtastic telemetry consumers can display the calculated percentage.
2. A compact `PRIVATE_APP` raw packet so the original ADC measurement is retained for future recalibration.

Raw packet format, version 1:

| Byte | Meaning |
|---:|---|
| 0 | `S` |
| 1 | `M` |
| 2 | Packet version = `1` |
| 3 | Moisture percent, 0–100 |
| 4–5 | ADC10 raw value, little-endian |
| 6–7 | Soil telemetry sequence, little-endian |

Keeping the raw ADC value means the percentage calibration can be changed later without losing the original sensor response.

Current fixed behavior:

- Automatic soil interval: **1 hour**.
- Automatic soil output channel: **Meshtastic channel 0**.
- Calibration endpoints: **ADC10 800 = 0%**, **ADC10 350 = 100%**.
- `SOIL CAL` reports the endpoints; it does not modify them.
- `SOIL READ` replies only by DM and does not create an automatic telemetry event.
- `SOIL TX` forces both the standard telemetry packet and the raw packet.
- The raw sequence counter restarts after a reboot.
- Normal Meshtastic apps can consume the standard `soil_moisture` field; the compact `PRIVATE_APP` packet requires a custom decoder/ingestion path.

## HOBO automatic telemetry

The HOBO path is inherited from the field-proven RAK HOBO Safe firmware.

- Uses HOBO `STATUS` and the logger write pointer rather than a blind radio timer.
- Uses the proven `NEWREAD64` record path.
- Detects the logger's actual logging interval.
- Automatically transmits only after a real new HOBO record is written.
- Manual `READ` does **not** consume or advance the automatic write-pointer baseline.
- `LOCK` persists the intended logger assignment across reboot.
- Supports MX2001, MX2201 and MX2203.
- MX2201/MX2203 temperature is emitted as normal Meshtastic environmental temperature telemetry.
- MX2001 retains the existing combined water-level/temperature private-packet behavior.

## Direct-message commands

Send commands as a direct Meshtastic text message to the node. Commands are case-insensitive; a leading `/` is optional where supported.

### Soil commands

| Command | What it does |
|---|---|
| `SOIL` | Takes a fresh soil reading and replies with moisture %, field-condition text, and raw ADC10. |
| `SOIL READ` | Same as `SOIL`. DM-only; does not create an automatic telemetry event. |
| `SOIL STATUS` | Shows the last reading with field-condition text, automatic interval, input pin and calibration endpoints. |
| `SOIL TX` | Takes a fresh reading, broadcasts standard soil telemetry + raw packet, and reports the field condition plus TX status by DM. |
| `SOIL CAL` | Shows the active 350–800 field calibration plus the observed wet/good/dry/watering reference points. |
| `SOIL HELP` | Lists every soil command; bare `HELP` also includes the full soil group. |

### HOBO commands

| Command | What it does |
|---|---|
| `LOGGER` | Shows HOBO model, MAC, BLE RSSI, logging interval, target and lock state. |
| `READ` | Requests a fresh HOBO measurement without consuming the automatic record pointer. |
| `LOCK` | Saves the currently identified HOBO as this station's logger. |
| `UNLOCK` | Clears the saved logger assignment and resumes discovery. |
| `AUTO` | Confirms pointer-gated next-record automatic HOBO operation. |

### Node / recovery commands

| Command | What it does |
|---|---|
| `HELP` | Returns three numbered messages containing the complete HOBO/system/recovery command set **and every soil command**. |
| `STATUS` / `HEALTH` | Compact node and self-recovery health. |
| `POWER` / `BATTERY` | Battery voltage, percentage, battery-present and charging state. |
| `BLE` | Shows central-link count, scanner state, and confirms that the HOBO state machine owns scanner/link lifecycle. |
| `WATCHDOG` | Shows the 90-second core watchdog, independent field-health watchdog channel, and sleep/halt behavior. |
| `STATS` | Recovery counts and boot/reset information. |
| `NODES` | Meshtastic NodeDB count. |
| `UPTIME` | Node uptime. |
| `VERSION` | Self-recovery firmware/platform identity. |
| `PING` / `WAKE` | End-to-end DM/liveness check. |
| `SCAN` | Legacy diagnostic command; v4 reports that BLE recovery is automatic and does not manipulate the scanner. |
| `RECONNECT` | Legacy diagnostic command; v4 does not force a link rebuild because scanner/link lifecycle is owned by the HOBO state machine. |
| `RECOVER` / `REBOOT` | Replies, then performs a safe non-destructive reboot. |

## Watchdog and unattended recovery

This branch uses the **Field-Recovery v2 nRF52840 recovery model**.

- The normal main-loop hardware watchdog is **90 seconds**.
- A second, independent field-health watchdog channel is allocated from the same nRF52840 WDT and can be deliberately starved when radio/BLE recovery is exhausted.
- Both watchdog channels run during CPU sleep/halt in these always-on environmental builds.
- A BLE connection attempt is cancelled after **30 seconds** if it does not complete.
- Three consecutive `STATUS` failures/timeouts or three automatic `NEWREAD64` timeouts rebuild the BLE link.
- Five exhausted BLE recovery cycles trip the independent field watchdog and force a hardware reset.
- Repeated unrecoverable SX1262 state loss also escalates to the field watchdog.
- A **12-hour preventive reboot** remains enabled during v2 burn-in as an independent final fallback.
- `RECOVER` / `REBOOT` schedules the same flash-safe, non-destructive whole-node reboot remotely.

Routine recovery must preserve:

- Meshtastic node identity
- LoRa/channel settings and PSKs
- NodeDB
- saved HOBO logger assignment

Factory erase is **not** part of normal recovery.

## Recommended bench / field validation

After flashing:

```text
PING
WATCHDOG
POWER
SOIL READ
SOIL STATUS
SOIL TX
LOGGER
READ
LOCK
LOGGER
AUTO
BLE
STATUS
```

For soil validation, compare `SOIL READ` against the current field references: about 350 soaked, 450 wet, 578 good mid-range, 668 on the moist/dry edge, 730 needing watering, and 800 bone dry.

For HOBO validation, lock the correct logger, reboot, confirm `LOGGER` restores the assignment, then wait through at least one real logger interval and verify automatic telemetry occurs only after the next logger record.

### Pass criteria

| Check | Required result |
|---|---|
| `SOIL READ` in dry soil | Plausible low percentage, a dry-condition text label, and stable ADC10 near 730–800. |
| `SOIL READ` in moist soil | Lower ADC10, higher percentage, and a matching WET/GOOD condition label. |
| `SOIL TX` | DM reports `telemetry=OK raw=OK`; receiver/dashboard gets the standard soil packet. |
| Reboot | Meshtastic identity, channel configuration and locked HOBO assignment remain intact. |
| One-hour run | A new automatic soil telemetry event is received. |
| HOBO interval | A HOBO packet is generated only after the logger write pointer advances. |
| `WATCHDOG` after 30 seconds | Reports `core=90s`, the field channel armed, and run-in-sleep enabled. |

## Troubleshooting

### Three flashes, pause, repeat

This is the nRF52840 low-voltage safe-boot loop. The firmware measured the regulated VDD rail below **2.7 V** and stopped before Meshtastic, HOBO and the USB console were initialized.

1. Disconnect the battery, solar input, SEN0308 and other accessories.
2. Leave the LoRa antenna attached.
3. Power the RAK19007 from a known-good 5-V USB-C source and press reset once.
4. If the pattern continues, remove power, firmly reseat the RAK4631, and retry.

A blank serial console during this exact three-flash pattern is expected because console initialization occurs after the power-safety check.

### Soil always reads 0% or 100%

- Confirm red is on `VDD`, yellow is on `AIN1`, and both black wires are on `GND`.
- Verify the signal is not on `VBAT`, `IO1`, `IO2`, `RX1` or `TX1`.
- Use `SOIL READ` repeatedly while moving between dry and moist material and compare the raw ADC10 value, not only the percentage.
- ADC10 near 0 in both saturated soil and water is expected for this calibration.

## Build target

```text
rak4631
```

The branch uses the same validated Meshtastic baseline as the RAK HOBO Safe build. The GitHub Actions workflow builds the RAK4631 release artifacts and publishes a permanent UF2/OTA copy for this branch.

Use the normal UF2 or BLE DFU package for routine updates. Do not use factory-erase firmware for ordinary upgrades.

## Scope and deployment status

- Hardware target: **RAK4631 + RAK19007 only**.
- Soil sensor: **DFRobot SEN0308 analog waterproof capacitive sensor**.
- HOBO support: **MX2001, MX2201 and MX2203**.
- Soil sampling, fixed calibration, standard telemetry, raw telemetry and DM commands are implemented in this branch.
- The exact SEN0308 calibration points above came from the bench setup documented for this project; field soil should still be checked against gravimetric or site-specific reference measurements when quantitative soil-water content matters.
