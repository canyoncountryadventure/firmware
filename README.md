# Fishlake Sentinel RAK V3 | Dual-pump + alarm monitor

**Hourly reporting compatibility:** the revised FLP2 reader/writer accepts actual report windows up to 61 minutes (60 minutes nominal plus up to 60 seconds of scheduler tolerance). The RAK direct command still supports 5/10/15/30/60 minutes. Both RAK and Heltec must run compatible firmware, and the Cloudflare commissioning plan's saved pump summary interval must match the radio to avoid false overdue alerts. High-water alarm timing is unchanged. New binaries require a successful build and installation; existing downloads/radios are not changed by a source commit alone.

**Target: RAK4631 + RAK19007 ONLY.** This is the Doctor Creek / Fishlake two-pump monitoring station. One RAK monitors **Pump 1**, **Pump 2**, and the existing isolated 120 V alarm interface. It sends the existing FLA1 alarm notifications immediately and transmits two-pump FLP2 summaries to the Fishlake **Heltec Gateway V2** at 15-minute intervals. No HOBO, ultrasonic, air-quality, Seeed or environmental measurement module is part of this build.

The code is published on this branch. **The corrected false-start detection and `PUMP SEND NOW` were source-tested and built successfully in [GitHub Actions run 50232408582](https://github.com/canyoncountryadventure/firmware/actions/runs/50232408582)**. The updated UF2/OTA packages were published with SHA256 checksums. **The bench-test radio still requires flashing with the newly built image**; changing the GitHub code or Cloudflare dashboard does not update a RAK automatically. Physical acceptance requires actual RAK / ADS1115 / conditioner testing; a successful software build does **not** prove a pump's final current calibration or the installation's safety. The installation's original independent alarm remains in service.

**Verified bench status (December 17, 2026 MST):** Fishlake Heltec **!92543130** recognized RAK **!8b4d7138** (approved registry revision 14) and Cloudflare received 5-minute FLP2 packets with data from both pump channels. These packets came from the previously flashed firmware, **before** the above false-start and send-now fixes; bench calibration was approximate and is **not** the final Fishlake motor calibration. The live Fishlake dashboard separately received corrections to interval start-count aggregation, one-CT/one-phase labeling, and the reference-only calibration notice.

## Download and build

- [V3 GitHub Actions](https://github.com/canyoncountryadventure/firmware/actions/workflows/build_fishlake_rak_v3.yml?query=branch%3AFishlake-Sentinel-RAK-v3)
- [RAK V3 verified releases](https://github.com/canyoncountryadventure/firmware/tree/Fishlake-Sentinel-RAK-v3/downloads/Fishlake-Sentinel-RAK-v3) (this directory appears **only after successful CI**, manifest and checksums)
- [Heltec V2 protocol and commands](https://github.com/canyoncountryadventure/firmware/blob/Fishlake-Sentinel-Gateway-v2/docs/FISHLAKE_GATEWAY_V2.md)
- [Flash preparation](Meshtastic/RAK4631/README.md)

Use the built **Fishlake-Sentinel-RAK-v3.uf2** with the RAK UF2 bootloader, or the matching **Fishlake-Sentinel-RAK-v3-OTA.zip** for Nordic BLE DFU. The OTA ZIP is for Nordic DFU, **not** Heltec ESP32 OTA. Verify SHA256SUMS.txt and BUILD-RAK4631.txt. Do not flash the RAK V3 image to Seeed or Heltec. Firmware is application-only and should retain the original Meshtastic identity, settings, BLE, LoRa and bootloader. The GitHub build target is `rak4631_fishlake_sentinel_v3`.

## Exact hardware and wiring

| Signal | RAK4631 / RAK19007 | Accessory |
|---|---|---|
| +3.3 V | 3V3_S / 3V3 | ADS1115 VDD and both SEN0211 conditioners VCC, in parallel |
| Common return | GND | ADS1115 GND, both SEN0211 GND, isolated alarm low-voltage reference |
| I2C data | SDA / P0.13 (GPIO13) | ADS1115 SDA |
| I2C clock | SCL / P0.14 (GPIO14) | ADS1115 SCL |
| Pump 1 | ADS1115 A0 | Conditioned DC analog output of SEN0211 #1 |
| Pump 2 | ADS1115 A1 | Conditioned DC analog output of SEN0211 #2 |
| ADS I2C address | ADDR to GND | ADS1115 address 0x48; A2/A3 unused |
| Facility alarm | RAK19007 AIN1 / P0.31 (GPIO31) | Isolated optocoupler output, **0–3.3 V ONLY** |

Each Seeed **60 A current clamp** plugs into its **own DFRobot SEN0211 AC signal conditioner**. Place each clamp around only **one** conductor for its pump. Do not place both supply and return conductors inside the clamp. Check the clamp secondary is appropriate for the conditioner before energizing. The SEN0211 conditioning board provides a nominal 0.2–2.8 V DC analog output; calibration against known current is required. This is not an isolated 120 V wiring input: the mains alarm must remain behind its rated optocoupler. The RAK is never connected directly to line voltage.

The ADS1115 is sampled alternately at approximately **100 acquired readings per second per pump** using 860-SPS single-shot conversion at +/-4.096 V full-scale. The alarm AIN1 uses its independent 5-ms SAADC qualifier, retaining V2's thresholds and original FLA1 path. The ADS channel must not be connected to 5 V output, an unconditioned CT secondary, or an unpowered floating signal.

## What V3 measures

- Live conditioned-current estimate and independent Pump 1 / Pump 2 status: **UNKNOWN, OFF, ON**.
- Startup maximum of the **conditioned output during the first 1.5 seconds**, startup duration window, running-current average / minimum / maximum, and configurable overcurrent indication.
- Cumulative runtime (seconds), **starts detected within each reporting interval** (not a lifetime total), completed cycles, last cycle duration, cycle average and maximum; interval sample quality and gaps.
- Motor starts require a **confirmed OFF-to-ON transition**: booting into an already-running pump, transient ADC gaps, and recovering from an UNKNOWN state do not manufacture starts. Unknown or missing CT measurements remain distinct from confirmed OFF.
- Two-pump **FLP2** report every **15 minutes** by default, PKI encrypted direct to Heltec gateway **!92543130**; no public broadcast.
- An eight-record bounded RAM queue for unsent intervals; last completed report can be replayed on a gateway `PUMP READ` request without manufacturing a new reading. **`PUMP SEND NOW` closes a fresh interval after at least five seconds and queues a new unique FLP2 packet**, maintaining alarm priority and the normal interval schedule from that point. Only a local mesh submission can be confirmed on the RAK; database receipt is verified on the gateway/server separately.
- Alternating, checksummed flash records for two pump calibration profiles. Lifetime starts/runtime checkpoint approximately once hourly and on calibration saves.
- Existing **FLA1** analog alarm unchanged: 400-ms assert, 2-second clear, configurable voltage thresholds, immediate change reports, one-minute alarm and five-minute normal heartbeats with 16-edge queue.

**Measurement limitations:** the SEN0211 conditions and filters the CT output. A 100-Hz ADC log cannot recover sub-cycle motor inrush that the hardware never passes through. Interpret the V3 “startup peak” as an *observed conditioned peak*, not true electrical inrush current. Both pumps are **uncalibrated by default**: V3 reports raw ADC and quality flag 2 / UNKNOWN rather than guessed amperage. Quality flag 1 means clipping/near-rail evidence. A missing ADS1115 produces UNKNOWN rather than an invented OFF state. The CT measures **current through a conductor**, not whether the conductor has voltage; a stopped motor with energized supply and an unpowered wire are indistinguishable by CT alone. A CT that comes loose can still mimic a true OFF/ON transition if the measured current crosses both thresholds.

## RAK direct DM reference

DM the **RAK's actual node ID** (not the Heltec). Commands are case-insensitive; wait at least three seconds between commands. Read-only commands can use normal DM routing; writes require **PKI direct message signed by a public key configured in this RAK's Meshtastic Admin Keys**.

| Command | Action |
|---|---|
| `VERSION` | Identify Fishlake Sentinel RAK V3 |
| `STATUS`, `ALARM READ`, `READ` | Existing FLA1 alarm reply |
| `DIAG`, `VOLTAGE`, `FAULT`, `THRESHOLDS` | Existing alarm diagnostic and V2 alarm settings |
| `THRESHOLDS SET 1800 2500 0 10` | Admin PKI: example alarm assert/clear in mV and wiring-fault hold seconds; 0 disables fault detection |
| `THRESHOLDS RESET` | Admin PKI: restore V2 alarm defaults |
| `PUMP STATUS`, `PUMP DIAG` | Both pumps: raw ADC, current mA, run state, ADC errors, pending queue |
| `PUMP 1 STATUS`, `PUMP 2 STATUS` | Per-pump calibrated values, raw, zero, factor, limits, starts/runtime |
| `PUMP 1 ZERO` | Admin PKI: **while pump 1 is OFF**, capture its current ADC zero and invalidate its old factor |
| `PUMP 1 CAL 12500` | Admin PKI: while a **known 12.5 A** is flowing, calibrate pump 1 using its latest raw reading |
| `PUMP 1 LIMITS 1500 650 40000` | Admin PKI: set on/off/overcurrent thresholds (mA); fault=0 disables current fault threshold |
| `PUMP 2 ZERO`, `PUMP 2 CAL 12500`, `PUMP 2 LIMITS ...` | Same independent procedures for pump 2 |
| `PUMP INTERVAL 15` | Admin PKI: report every 5, 10, 15, 30 or 60 minutes |
| `PUMP READ` | **Gateway PKI source only**: replay latest completed interval as FLP2; deduplicated in Cloudflare |
| `PUMP SEND NOW` | **Admin-key PKI or gateway PKI**: close a **new** interval (minimum five seconds since prior close) and queue a fresh FLP2 report for Cloudflare; alarm queue retains priority |
| `PUMP HELP`, `PING`, `HELP` | Help and diagnostic replies |

**Use actual meter readings in milliamps.** For example, 9.3 A is `CAL 9300`, not `CAL 9.3`. Calibration is calculated independently for each pump using the configured zero, so moving a clamp or changing a conditioner requires a new ZERO and CAL. Remote successful saves are read back from flash before activation; settings survive reboot. Default ON/OFF are 1500/650 mA (200-ms ON confirmation and 500-ms OFF confirmation), and fault=0 (disabled); these are commissioning placeholders, not pump-specific operating limits. The ZERO readings (such as 43/47) are ADC counts, **not milliamps**. During benchtop use, 10x line splitter openings multiply the effective sensed current, and an incompletely closed CT core is not a valid calibration reference. **The Cloudflare commissioning form is reference-only: it does not program the RAK; use PKI DMs for actual RAK ZERO, CAL and LIMITS.**

## Commissioning sequence

1. Confirm the actual radio is RAK4631 + RAK19007, suitable antenna attached, ADS1115 at I2C address 0x48, pump conditioners share 3V3/GND, alarm is on AIN1 and still safely isolated.
2. Flash **only** the verified V3 hardware-specific package. In Meshtastic set region US915, same LongFast frequency/channel as Fishlake Heltec, and exchange PKI public keys. Set the operator's public key as a local **Admin Key** on the RAK. Keep the RAK bootloader intact.
3. Run `VERSION`, `PUMP DIAG`, `PUMP 1 STATUS`, `PUMP 2 STATUS`, `VOLTAGE`. Check ADC read counter grows, errors do not, raw values change when a known load turns on, and the existing alarm changes independently.
4. With each pump **OFF**, issue `PUMP 1 ZERO` and `PUMP 2 ZERO`. Use a line splitter, an appliance and Kill A Watt for independent known-current tests. Energize one load at a time and apply `PUMP 1 CAL <known_mA>` and the equivalent Pump 2 command. Observe multiple ON/OFF cycles and compare against the meter; verify high-load signal does not clip.
5. Choose pump-specific `LIMITS` only after measuring baseline/running current, and confirm `PUMP STATUS` shows realistic mA and state transitions. Test restart/startup detection, fault threshold logic and one-pump-only operation.
6. In **Fishlake Admin > Approved node registry**, confirm that RAK **!8b4d7138** is still the assigned Doctor Creek station and that the gateway acknowledges the desired revision. The December 17 bench check confirmed applied registry revision **14** with RAK as the active node; Seeed **!c22d7fec** is historical inventory, not the current assigned station. On replacement installations, always validate the actual ID and acknowledged registry rather than assuming these historical values remain current.
7. Confirm Heltec **!92543130** (V2) receives FLA1 and an actual 140-byte FLP2 packet and that the Fishlake cloud stores one row with each pump's metrics. From Heltec send `POLL PUMP !8b4d7138` to replay the last completed interval. With the **updated firmware actually flashed**, use a PKI admin direct DM **to the RAK**: `PUMP SEND NOW` to generate a new sequence immediately (after at least five seconds of a new interval). Verify a replay is deduplicated while send-now creates a new Cloudflare row. Neither command by itself guarantees receipt; inspect the gateway and D1 records.
8. Test Wi-Fi outage/return, RF loss, empty ADS1115, restart and 15-minute cadence; validate alarm remains independent. Only then configure client notifications and optional rescue polling. The site is initially **one station/two pumps/one alarm**; additional stations require separate onboarding.

**Heltec V2 commands:** `VERSION`, `STATUS`, `DIAG`, `PING`, `SYNC`, `HEALTH`, `POLL !node`, `POLL PUMP !node`, `STATUS !node`. Relay-only Meshtastic radios do not need a Fishlake station registry entry.

## Files and protocol compatibility

- `src/modules/FishlakeSentinelModule.cpp/.h`: single integrated alarm + ADS1115 module and PKI DMs.
- `src/modules/FishlakePumpMonitor.h`: host-testable dual-motor state analysis and interval queue.
- `src/modules/FishlakePumpProtocol.h`: **byte-for-byte same 140-byte FLP2 wire contract** as Heltec V2. Two 56-byte pump blocks, 13 uint32 metrics, fixed offsets, little endian. Record identity is `node + boot + sequence`.
- `src/modules/FishlakePumpStorage.h`: alternating checksum + readback persistence, separate from alarm V2 slots.
- `test/test_fishlake_sentinel/test_pumps.cpp`: two-pump states, interval statistics, wire encode/decode, replay, uncalibrated behavior, ADC gaps, verified OFF→ON starts and fresh send-now report intervals.
- `.github/workflows/build_fishlake_rak_v3.yml`: compile, verify UF2/OTA package, publish checksummed downloads after green CI.

No changes to the functioning Moab watershed firmware, Fishlake Seeed V2, or deployed Heltec V2 are required simply to compile this isolated RAK V3 source.
