# RAK Water Distance + HOBO V9

**Adaptive water monitoring candidate, RAK4631 / RAK19007.** Only flash after verified CI publishes files. V7 and V8 are unchanged. No temperature compensation changes.

## Downloads
- [USB UF2](https://raw.githubusercontent.com/canyoncountryadventure/firmware/RAK-Water-Distance-HOBO-v9/downloads/RAK-HOBO-v9/field-rak-water-hobo-v9-unified.uf2)
- [BLE DFU OTA ZIP](https://raw.githubusercontent.com/canyoncountryadventure/firmware/RAK-Water-Distance-HOBO-v9/downloads/RAK-HOBO-v9/field-rak-water-hobo-v9-unified-OTA.zip)
- [Checksums and dated files](https://github.com/canyoncountryadventure/firmware/tree/RAK-Water-Distance-HOBO-v9/downloads/RAK-HOBO-v9)
- [Build and tests](https://github.com/canyoncountryadventure/firmware/actions/workflows/build_rak_water_v9.yml)
- [V8 rollback, complete wiring and original command reference](https://github.com/canyoncountryadventure/firmware/tree/RAK-Water-Distance-HOBO-v8) | [V7 original sensor rollback](https://github.com/canyoncountryadventure/firmware/tree/RAK-Water-Distance-HOBO-v7)

404 means not published. Never use inherited V8 files as V9. Use app-only DFU/UF2; do not factory-reset. Verify VERSION after installation.

## Quick start

Calibration, configured sensor, legacy interval and sample count remain in the V8 A/B record. New settings use separate CRC-verified A/B slots. Default mode INSTANT for migration compatibility; set 20 samples and explicitly enable adaptive:
```
VERSION
WATER SENSOR
WATER CAL STATUS
SAMPLES 20
MODE ADAPTIVE
ADAPT STATUS
QC STATUS
WATER READ
WATER TELEMETRY NOW
```
SEN0313 and MB7388 retain Pololu IO1/8-second settle; DYP-A08 controlled UART uses direct 3.3V, crossed TX/RX, 9600 baud, 0x00 trigger. Existing HOBO, BLE, HUB, watchdog, radio routing and sensor drivers unchanged. [Full legacy reference](README-V8.md) includes flashing/wiring, calibration and all original commands. Bare READ is HOBO; use WATER READ for distance. Meshtastic RF parameters remain user configured.

## Modes
| Command | Sample interval | Routine report |
|---|---|---|
| MODE INSTANT | WATER INTERVAL | Every burst |
| MODE MEDIAN15 | 5 min | 15 min |
| MODE MEDIAN30 | 10 min | 30 min |
| MODE MEDIAN60 | 15 min | 60 min |
| MODE ADAPTIVE | 15 min | 60 min |
| AGG MEAN / AGG MEDIAN | unchanged | Normal aggregation method |

Adaptive flood 5 min sample / 5 min report; recovery 5 min sample / 15 min report; 30 min quiet hold. Triggers 50 mm consecutive rise, 100 mm cumulative rise within 30 min or configured absolute stage. Shorter distance means rising water. Confirm suspect changes; failed suspected flood enters WATCH and samples faster, sends invalid telemetry. Clear within 20 mm of pre-event distance or configured calibrated stage. Renewed rise/high water returns to FLOOD. Baseline needed for rate triggers. Manual FLOOD ON / FLOOD AUTO. 15-min detection can miss rapid events, adjust before storms.

## Quality control
3–20 fresh samples, twice count max attempts per burst. Median, spread and MAD. Retry after 5 sec if spread >50 mm, MAD >10 mm, insufficient samples, or >50 mm jump from accepted automatic baseline. Maximum three bursts; confirmed clean coherent rise or agreeing repeat accepted. Calibration stricter (spread <=20 mm). Failed verification invalid, no fabricated stage. Spread 21–50 mm questionable. QC STATUS exposes counts and last burst spread/MAD. Normal composites need >=50% expected accepted bursts except transitions. Manual reads do not enter window. Flood thresholds are provisional; field validation mandatory.

## Commands (DM, optional WATER prefix)
| Command | Meaning |
|---|---|
| MODE / ADAPT STATUS / FLOOD STATUS | Mode, state, intervals |
| ADAPT SAMPLE 15MIN / ADAPT REPORT 1HR | Normal timing |
| FLOOD SAMPLE 5MIN / FLOOD REPORT 5MIN | Event timing |
| RECOVERY SAMPLE 5MIN / RECOVERY REPORT 15MIN / RECOVERY HOLD 30MIN | Recovery |
| QC SPREAD 50MM / QC MAD 10MM / QC JUMP 50MM | QA limits |
| FLOOD TRIGGER 50MM / FLOOD SUSTAINED 100MM / FLOOD QUIET 20MM | Stage change / recovery |
| FLOOD HIGH 2FT / FLOOD HIGH OFF | Absolute stage, calibrated |
| FLOOD CLEAR 0.95FT / FLOOD CLEAR AUTO | Clear elevation |
| FLOOD ON / FLOOD AUTO | Force / automatic |
| QC STATUS / BUFFER STATUS | Quality, buffer and peak |
| AGG MEAN / AGG MEDIAN | Normal aggregation |
| ADAPT EXTENDED ON / OFF | Optional companion protocol; OFF by default |
| ADAPT DEFAULTS | Defaults, preserve mode/calibration |
| ADAPT HELP | Command reference |

Sample >=60s, report exact multiple of sample and <=3h. Adjust report first when lengthening sample; sample first when shortening report. Mode changes discard partial window. WATER INTERVAL controls INSTANT only. Settings persist. Manual WATER TELEMETRY NOW is fresh reading, not buffer flush.

## Telemetry / limitations
Legacy DS1 24-byte packet unchanged, normal representative stage, latest event stage, invalid flags. Existing gateway compatible with DS1; explicit warning and full scientific data require decoder changes. Optional DQ1 companion described in [protocol](ADAPTIVE-PROTOCOL.md); **do not enable before gateway/backend validation**. Window RAM retains up to 180 burst medians, times, spread/MAD, missed count; peak distance and time retained for event. Unfinished windows/event state lost on reboot; configuration persists. Allocation failure retains window, enqueue does not prove receipt; no end-to-end acknowledgment or permanent raw sample logging. DQ adds packets. No Cloudflare/Neon change in this release. For discharge volume calculate CFS per accepted stage, not from mean stage alone.

## Validation
CI runs legacy preservation, DYP protocol, production sampling harness and adaptive C++ tests, app-only chip/source/OTA verification, checksums and publish. Field tests: stationary target, 367 mm spread, low-spread wrong echo, simulated rising/receding flood and relapse, incomplete windows, power/airtime, reboot, old gateway, HOBO comparison. CI is not hardware/field certification. Roll back to V8 for DYP or V7 original sensors if needed.

### Existing radio reset commands
`REBOOT` is the watchdog-origin hardware reset; `SOFT REBOOT` and `RADIO RESET` reset the CPU without deliberate identity erasure. `LAST RESORT` is destructive. See the preserved [V8 reference](README-V8.md) for details.
