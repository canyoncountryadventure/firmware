# RAK Water Distance + Dual HOBO V11

<!-- DOC_AUDIT_20261202_START -->
## Release status and version selection — December 2, 2026

Published corrected dual-HOBO water-distance release, with Pack Creek bench/initial deployment evidence. Use the e8ee933 corrected package and matching checksum; retain physical validation limits below. Current watershed gateway/backend routing is Cloudflare; older inherited Neon text is historical.

[Complete firmware version index](https://github.com/canyoncountryadventure/firmware/blob/field-self-recovery-v2/README.md). Download links below were checked against GitHub file metadata; published links are pinned where the publication ref was available. Read the checksum/build manifest for the exact revision. Existing commands and deployment notes below apply to **this version**, and dated incident notes are historical. A build or published file does not establish field stability. Application updates and bootloader upgrades are separate; use the matching hardware's update method and preserve identity, keys and calibration.
<!-- DOC_AUDIT_20261202_END -->

**Published RAK4631 / RAK19007 water-distance + dual-HOBO release, corrected build e8ee933.** CI passed; operator confirmed corrected dual-logger bench operation and flashed Pack Creek at approximately 2:50 PM MST on December 1, 2026. Subsequent Pack Creek MX2001, SEN0313 and MX2501 observations reached the watershed database. This is initial field acceptance, not a long-duration reliability or accuracy guarantee. V10 ultrasonic module, drivers, calibration storage, QC, automatic aggregation, rolling DM averaging, flood logic and RF routing unchanged. Existing V10 single-HOBO lock remains the primary; secondary is opt-in. V11 adds time-shared BLE connections for MX2001 and MX2501, not simultaneous links.

## V11 connection handover correction — December 1, 2026

Initial physical dual-logger test saved both assignments and read MX2001, but the MX2501 pointer remained zero and targeted reads timed out. Source audit found the scanner selected the secondary address correctly while the connection callback still compared against the primary address. Corrected the callback to use the active slot's address and release rejected attempt state. The actual callback regression harness now checks acceptance of the secondary and rejection of the primary while the secondary is selected. Dual LOGGER/AUTO STATUS includes link:0/1; active identifies the selected slot, not proof of connection. The corrected artifact passed CI and the initial physical dual-logger test. Both lock files and ultrasonic logic are unchanged. The original 51fcb53 binary is superseded; do not use it. Missing-logger, repeated reboot and long-term field testing remain open.

**December 7 status:** V12 is the newer published image with persistent WATER OFF/ON, but DYP BLE/watchdog trouble remains under investigation. Keep the corrected V11 image as a rollback option; do not treat rollback as a proven cure. See the December 7 incident note below.

## Install and downloads — corrected December 1 build

- [Application-only USB UF2](https://raw.githubusercontent.com/canyoncountryadventure/firmware/39f7a533c403869c464fa0174ece8e09ea06b6f5/downloads/RAK-HOBO-v11/field-rak-water-hobo-v11-12-01-26-e8ee933-unified.uf2) — 1,543,680 bytes.
- [Nordic BLE DFU OTA ZIP](https://raw.githubusercontent.com/canyoncountryadventure/firmware/39f7a533c403869c464fa0174ece8e09ea06b6f5/downloads/RAK-HOBO-v11/field-rak-water-hobo-v11-12-01-26-e8ee933-unified-OTA.zip) — 772,769 bytes.
- [SHA-256 checksums](https://raw.githubusercontent.com/canyoncountryadventure/firmware/39f7a533c403869c464fa0174ece8e09ea06b6f5/downloads/RAK-HOBO-v11/SHA256SUMS.txt) · [Passing CI](https://github.com/canyoncountryadventure/firmware/actions/runs/46739911346) · [V10 rollback](https://github.com/canyoncountryadventure/firmware/tree/RAK-Water-Distance-HOBO-v10).
- [HOBO-only RAK Safe V7](https://github.com/canyoncountryadventure/firmware/tree/RAK-HOBO-Safe-v7) is a separate single-logger build, not a substitute for V11.

Links above are pinned to the publication commit; the source revision is e8ee933383a41c52e84de8ae98ac7db573e4110d. Verify the downloaded SHA-256, export mesh settings and record sensor calibration before updating. Use the intact ZIP for BLE DFU or UF2 via USB bootloader; no factory erase. Verify VERSION, region, identity, channels, calibration and both logger locks after update. V11 does not contain the Seeed V7/V8 non-destructive preference journal.

## Pack Creek dual HOBO setup

1. With the existing MX2001 connected, use LOGGER and confirm its identity. If not locked, send LOCK or LOCK MX2001 <MAC>, then verify connection and STATUS baseline.
2. Send `LOCK MX2501 D6:72:72:0F:FD:05` for Pack Creek while the primary is connected and idle. Pack Creek MX2001 is F1:0D:9D:29:C3:2D; the MX2501 address is corroborated by received Neon observations. For other sites substitute the actual logger MAC (bench pH MAC F4:5E:4C:E3:AF:48 is not the field unit). A separate persistent secondary record is saved. Primary lock is unchanged.
3. Send LOGGER or AUTO STATUS; check both independent pointers, intervals and TX counters. Send READ MX2001, READ MX2501, READ ALL (two replies). Bare READ continues to target MX2001 in dual mode. WATER READ continues to target the ultrasonic rolling average.
4. Confirm both logger reports after reconnect and reboot. UNLOCK MX2501 while primary is active/idle disables secondary; primary remains assigned. Remove secondary before changing the primary lock. HOBO BLE OFF disables all HOBO polling and leaves ultrasonic operation intact.

Single central connection rotates between assigned addresses. Model-specific advertisement evidence and validated GATT response are required. Each slot keeps independent last-sent pointer and counter in RAM; reconnecting does not reset the slot baseline. First observation seeds baseline; only subsequent new pointers produce automatic telemetry. Short intervals use half-interval target checks, longer intervals 30 s; handover, missing logger and radio delays can skip historical records. Not a guarantee of every 20-second record. Visits aim for bounded 45 s recovery/handover; targeted reads may take up to two minutes. Missing sensor does not intentionally erase the other assignment. No automatic historical backfill. The V10 recovery/watchdog policy is retained, not the separate Safe V6 policy. Dual polling increases BLE activity; measure power consumption in field.

MX2001 MX2 packets unchanged; MX2501 PH1 carries pH, temperature C, electrode mV and MAC; both respect HUB routing. Heltec V17 now decodes PH1 and targeted pH DM replies; Pack Creek and Mill Creek pH use Neon moab_watersheds, while Cloudflare handles polling controls. The watershed dashboard has a separate pH card, chart and measurement/CSV columns. Do not infer pH from voltage or confuse MX2501 temperature with the primary stage logger. No MX2501 battery conversion. [MX2501 bench evidence](https://github.com/canyoncountryadventure/firmware/tree/RAK-HOBO-MX2501-Lab-v1).

## Validation gate

V10 regression suite, native MX2501 codec and independent slot tests, app-only UF2/OTA verification. Physical tests remain required: dual discovery, two distinct pointers and counters, targeted READs, missing secondary and missing primary, reconnect, reboot, 20 s and field intervals, V10 WATER READ/ADAPT STATUS/QC STATUS and calibration, and gateway intake. Initial Pack Creek deployment is complete; further rollouts require site-specific validation. Existing ultrasonic RAM windows reset on reboot as in V10.

---

## Historical V10 documentation (not current V11 status)

**RAK4631 / RAK19007. V10 adds rolling DM aggregation to the V9 scheduler base. Field validation pending.** Flash only verified V10 CI artifacts. V7–V9 remain unchanged.

## V10 rolling WATER READ
- Scheduled bursts retain existing QC and AUTO aggregation (`AGG MEAN` or `AGG MEDIAN`).
- Independent volatile 180-point ring retains accepted burst medians after AUTO clears its own window. In normal mode `WATER READ` returns the arithmetic mean of up to the report/sample ratio, within the configured report interval. Five-minute sampling and hourly reporting means up to 12. Fresh cached reads do not energize the sensor.
- Empty/stale/failed cache: one fresh QC-checked burst, return its median and seed only the DM ring. Failure returns no invented stage. One to eleven available bursts yield a partial mean; twelve yield the full mean. A busy sensor may return busy; retry after the current job.
- Flood/WATCH/recovery/INSTANT: newest recent accepted burst, not a long mean. Uncertainty bypasses cached data for fresh QC. Transitions, sensor reinitialization, recalibration, timing/QC changes and reboot discard history. A failed scheduled measurement blocks reuse until a good burst. Monotonic timestamps protect against clock rollover.
- `WATER RAW` remains a fresh diagnostic; `WATER VERIFY`, `WATER TELEMETRY NOW`, bare HOBO `READ`, calibration and radio settings retain their prior behavior.
- Heltec's existing text fields remain compatible. `Bursts:N Mean/Latest Age:Ns` or `Bursts:1 Fresh` appears in the DM; existing gateway does not store that suffix in the dashboard. Cached spread/MAD are maximum within-burst values.
- Pack Creek: `SAMPLES 20`, `MODE ADAPTIVE` (only if needed), `ADAPT SAMPLE 5MIN`, `ADAPT REPORT 1HR`, `AGG MEAN`, `ADAPT STATUS`, `WATER READ`. Compare DM and AUTO separately since rolling and fixed windows need not align. Smoothing does not guarantee bias removal.
- Validate reboot, partial/full buffer, AUTO clearing, stale or rejected bursts, flood, raw diagnostics, gateway ingest and HOBO reference in the field.

## V10 downloads (after green CI and publication)
- [USB UF2](https://raw.githubusercontent.com/canyoncountryadventure/firmware/1ed3a5bec168b334bfc715261b242000a51d1bf6/downloads/RAK-HOBO-v10/field-rak-water-hobo-v10-unified.uf2)
- [BLE DFU OTA ZIP](https://raw.githubusercontent.com/canyoncountryadventure/firmware/1ed3a5bec168b334bfc715261b242000a51d1bf6/downloads/RAK-HOBO-v10/field-rak-water-hobo-v10-unified-OTA.zip)
- [Dated files and SHA256](https://github.com/canyoncountryadventure/firmware/tree/RAK-Water-Distance-HOBO-v10/downloads/RAK-HOBO-v10)
- [V10 CI](https://github.com/canyoncountryadventure/firmware/actions/workflows/build_rak_water_v10.yml?query=branch%3ARAK-Water-Distance-HOBO-v10)
- [Verified V9 rollback](https://github.com/canyoncountryadventure/firmware/tree/RAK-Water-Distance-HOBO-v9)

A 404 means not published. Inherited V9 binaries are not V10. App-only update preserves configuration. Confirm VERSION after flashing. No radio has been flashed by this source change.

## Historical V9 documentation (not current gateway/backend status)
**Published adaptive water monitoring firmware, RAK4631 / RAK19007. Initial DYP-A08 bench deployment November 30, 2026; field validation ongoing.** Only flash verified CI artifacts. V7 and V8 are unchanged. No temperature compensation changes.

## V9 scheduler correction — November 30, 2026

In-place V9 correction; no V10, no changes to calibration storage, sensor drivers, radio settings, aggregation or flood thresholds. Pack Creek and DYPA08 2 showed valid DS1/DQ1 reports immediately followed by invalid reports with zero buffered points and zero missed samples. The cause is an outdated scheduler clock after a completed sampling job publishes and updates the report timestamp. Unsigned subtraction could make a newly completed report look overdue.

The correction refreshes the clock after sampling and reinitialization, uses wrap-safe deadline comparisons, and prevents transmission of an untouched or already-cleared window. A genuinely failed burst still increments the missed count and reports invalid; WATCH/FLOOD transitions retain their immediate-report behavior. Failed packet allocation retains the buffered window and retries after five seconds. The production scheduler regression harness exercises all five modes, stale clocks, empty buffers, actual failures, allocation retry, flood/watch, and 32-bit clock rollover.

**Flash gate:** the generic download filenames may still point to the original V9 until this correction's CI build and publication succeed. Do not flash them as corrected until the dated artifact matches the scheduler-fix commit and the build is green. Use the application-only UF2 or OTA ZIP; retain calibration and configuration. Verify VERSION/source SHA, WATER CAL STATUS, ADAPT STATUS, QC STATUS and subsequent scheduled reports. At Pack Creek, check that valid hourly SEN0313 reports are no longer followed by empty invalid packets; confirm at least two normal report cycles and that genuine invalid readings remain visible. No database or gateway changes are required for the firmware correction itself.

## V9 rollback downloads (historical)
- [USB UF2](https://raw.githubusercontent.com/canyoncountryadventure/firmware/5d87ec9a7da5628590d37c2ec28105aca4fe1429/downloads/RAK-HOBO-v9/field-rak-water-hobo-v9-unified.uf2)
- [BLE DFU OTA ZIP](https://raw.githubusercontent.com/canyoncountryadventure/firmware/5d87ec9a7da5628590d37c2ec28105aca4fe1429/downloads/RAK-HOBO-v9/field-rak-water-hobo-v9-unified-OTA.zip)
- [Checksums and dated files](https://github.com/canyoncountryadventure/firmware/tree/RAK-Water-Distance-HOBO-v9/downloads/RAK-HOBO-v9)
- [Build and tests](https://github.com/canyoncountryadventure/firmware/actions/workflows/build_rak_water_v9.yml)
- [V8 rollback, complete wiring and original command reference](https://github.com/canyoncountryadventure/firmware/tree/RAK-Water-Distance-HOBO-v8) | [V7 original sensor rollback](https://github.com/canyoncountryadventure/firmware/tree/RAK-Water-Distance-HOBO-v7)

404 means not published. Never use inherited V8 files as V9. Use app-only DFU/UF2; do not factory-reset. Verify VERSION after installation.

## Initial deployment and operating status — November 30, 2026

Both DYP-A08 test radios were flashed with V9. Operator-reported DM checks and initial telemetry confirmed adaptive mode on DYPA08 1 and instant mode on DYPA08 2. Both use 20 samples per burst and a 10-minute normal measurement/reporting schedule after the operator changed Sensor 1 to `600/600s`. Initial QC checks showed 8 and 9 passes respectively, zero rejects/retries and zero spread/MAD in the last burst. These are initial bench results, not proof of absolute accuracy, flood response or long-term stability. The counters were observed before completion of the comparison; they are not live values.

[Heltec V15 R2 gateway](https://github.com/canyoncountryadventure/firmware/tree/Heltec-Gateway-v15) has been installed and verified by OTA; it supports DS1 and optional DQ1. The Cloudflare extended intake/schema and end-to-end receiver validation remain pending. Leave `ADAPT EXTENDED OFF` on deployed RAKs until those steps are complete.

## Quick start

Calibration, configured sensor, legacy interval and sample count remain in the V8 A/B record. New settings use separate CRC-verified A/B slots. Default mode INSTANT for migration compatibility; prior saved sample count, legacy interval and calibration are retained. QA/QC applies in every mode. No commands are required to continue the old schedule after a successful upgrade. To explicitly configure 20 samples and enable adaptive:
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

Use ADAPTIVE for stream monitoring where event response matters; use fixed MEDIAN modes when an unchanging buffered schedule is required, and INSTANT for one report per accepted burst or controlled comparison tests. Quality control is active in every mode. The names of the fixed MEDIAN modes describe their default schedules; `AGG MEAN` / `AGG MEDIAN` select the normal aggregation method.

Adaptive flood 5 min sample / 5 min report; recovery 5 min sample / 15 min report; 30 min quiet hold. Triggers 50 mm consecutive rise, 100 mm cumulative rise within 30 min or configured absolute stage. Shorter distance means rising water. Confirm suspect changes; failed suspected flood enters WATCH and samples faster, sends invalid telemetry. Clear within 20 mm of pre-event distance or configured calibrated stage. Renewed rise/high water returns to FLOOD. Baseline needed for rate triggers. Manual FLOOD ON / FLOOD AUTO. 15-min detection can miss rapid events, adjust before storms.

## Quality control
3–20 fresh samples, twice count max attempts per burst. Median, spread and MAD. Retry after 5 sec if spread >50 mm, MAD >10 mm, insufficient samples, or >50 mm jump from accepted automatic baseline. Maximum three bursts; confirmed clean coherent rise or agreeing repeat accepted. Calibration stricter (spread <=20 mm). Failed verification invalid, no fabricated stage. Spread 21–50 mm questionable. QC STATUS exposes counts and last burst spread/MAD. Normal composites need >=50% expected accepted bursts except transitions. Manual reads do not enter the AUTO window; V10 fresh fallback seeds only independent DM history. Flood thresholds are provisional; field validation mandatory.

## Read-only statistics

- `QC STATUS`: accepted/pass, rejected and retry counters, latest burst spread and median absolute deviation (MAD), limits, sample count and jump threshold. A jump above the threshold triggers verification, not automatic rejection. Zero spread/MAD demonstrates repeatability, not absolute accuracy.
- `BUFFER STATUS`: accepted buffered measurements, aggregate statistics and event peak; an empty window or no recorded event is not a zero water level.
- `ADAPT STATUS`: mode, state and sampling/reporting intervals in seconds (first sample, then report); adaptive settings may be displayed while INSTANT is active.
- `FLOOD STATUS`: flood state and configured triggers. Rate-based flood/recovery scheduling applies in ADAPTIVE mode.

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

Sample >=60s, report exact multiple of sample and <=3h. Every intermediate interval pair must also be valid. From the default adaptive 900/3600 seconds, send `ADAPT SAMPLE 10MIN`, then `ADAPT REPORT 10MIN`, then `ADAPT STATUS` to confirm 600/600 seconds. Mode changes discard partial window. WATER INTERVAL controls INSTANT only. Settings persist. Manual WATER TELEMETRY NOW is fresh reading, not buffer flush.

## Telemetry / limitations
Legacy DS1 24-byte packet unchanged, normal representative stage, latest event stage, invalid flags. Existing gateways remain compatible with DS1. Heltec V15 R2 adds DQ1 forwarding; live Cloudflare decoding/storage, dashboard display and flood notification validation remain pending. Optional DQ1 companion described in [protocol](ADAPTIVE-PROTOCOL.md); **do not enable before gateway/backend validation**. Window RAM retains up to 180 burst medians, times, spread/MAD, missed count; peak distance and time retained for event. Unfinished windows/event state lost on reboot; configuration persists. Allocation failure retains window, enqueue does not prove receipt; no end-to-end acknowledgment or permanent raw sample logging. DQ adds packets. No Cloudflare/Neon change in this release. For discharge volume calculate CFS per accepted stage, not from mean stage alone.

## Validation
CI runs legacy preservation, DYP protocol, production sampling harness and adaptive C++ tests, app-only chip/source/OTA verification, checksums and publish. Field tests: stationary target, 367 mm spread, low-spread wrong echo, simulated rising/receding flood and relapse, incomplete windows, power/airtime, reboot, old gateway, HOBO comparison. CI is not hardware/field certification. Roll back to V8 for DYP or V7 original sensors if needed.

### Existing radio reset commands
`REBOOT` is the watchdog-origin hardware reset; `SOFT REBOOT` and `RADIO RESET` reset the CPU without deliberate identity erasure. `LAST RESORT` is destructive. See the preserved [V8 reference](README-V8.md) for details.


### December 7 field-readiness and Bluetooth incident

A DYP-A08 pair temporarily stopped advertising in phone BLE apps. DYP1 subsequently produced V12 serial logs showing a watchdog reset, successful Bluetooth advertising/phone connection and another serial interruption; DYP2 returned to Meshtastic after loading V11. A crossed wire was suspected. This does not establish whether power/wiring, runtime state, or firmware caused either failure; V11 is not a proven cure. Use a known-good USB data cable, disconnect sensor/battery/solar for isolated bench checks, verify the UF2 bootloader identity, capture serial/reset diagnostics, and confirm stable application BLE plus LoRa before unattended deployment. Do not factory erase during first-line diagnosis.

V11/V12 share the HOBO and DYP UART drivers. The audit identified potential unbounded UART flush/drain paths and destructive filesystem recovery paths inherited from the RAK base; these remain risks, not proven causes. Neither includes Seeed V7's full non-destructive preference journal. For water-only DYP stations, `HOBO BLE OFF` persists disabling HOBO central scans/connections/retries while retaining phone BLE and LoRa water telemetry; use `HOBO BLE ON` before logger acquisition. Verify `VERSION`, `WATCHDOG`, `UPTIME`, `HEALTH`, `STATS`, `DIAG`, `WATER SENSOR` and `QC STATUS`. Record calibration and configuration externally. Normal preventive reset is 12 hours plus 5-second drain grace; the 90-second hardware watchdog is separate. Do not confuse a watchdog reset with the scheduled reset or a BLE disconnect. No new firmware fix is included in this documentation update.
