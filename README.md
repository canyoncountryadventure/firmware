# Fishlake Sentinel V2 — configurable analog thresholds

## Release and scope status — December 11, 2026

**Alarm-only analog source, not the two-pump firmware.** The RAK4631 and Seeed target sources and build workflow exist, but the expected RAK `BUILD-RAK4631.txt` and `SHA256SUMS.txt` in the V2 download directory were not present at this audit. Do not flash a guessed or inherited V1 package. Wait for a successful publication of both hardware-specific packages and verify checksums. The workflow publishes `Fishlake-Sentinel-v2-RAK4631.uf2`, `Fishlake-Sentinel-v2-RAK4631-OTA.zip` and matching Seeed files together. [Workflow](https://github.com/canyoncountryadventure/firmware/actions/workflows/build_fishlake_sentinel_v2.yml).

V2 implements analog alarm qualification and authorized PKI threshold commands only. It does not acquire ADS1115 pump signals, calculate two-pump interval metrics, encode FLP2 or implement the dashboard's pump calibration commands. Those are a separate RAK V3 task. The live Heltec V2 is installed; current gateway-applied station is Seeed !c22d7fec. To substitute a RAK, save its actual node ID in Fishlake admin, record make RAK and verify applied registry acknowledgement. Do not assume alarm or pump acceptance from gateway heartbeat alone. Keep pump rescue disabled until compatible firmware is validated. [Gateway V2 guide](https://github.com/canyoncountryadventure/firmware/tree/Fishlake-Sentinel-Gateway-v2).


One shared firmware source, two hardware-specific application packages. Do not cross-flash.

| Hardware | Analog signal connection |
| --- | --- |
| Seeed XIAO nRF52840 + standard Wio-SX1262 | D0/A0 (P0.02), not BTB carrier |
| RAK4631 + RAK19007 | AIN1 (P0.31 / GPIO31), **not old IO1** |

No external or internal pull resistor. Connect only a verified isolated low-voltage output (instantaneous 0–3.3 V) and radio-side GND; no mains, neutral or 5 V on GPIO. No GPS or conflicting accessories. RAK AIN1 must not be assigned to a button or another module. Preserve identity and LoRa/PKI settings. Existing gateway is !92543130; it currently accepts only Seeed !c22d7fec. An actual RAK substitution requires explicitly updating the gateway and server allowlist/mapping first. No simultaneous station reassignments or cloud changes made.

## DM commands

Case-insensitive, wait at least three seconds between commands. For write commands, configure the **sending radio's public key** as an Admin Key on the target radio in Meshtastic Security using local BLE. Send a private PKI DM. Legacy channel-encrypted DMs may read but cannot change thresholds.

| Command | Response |
| --- | --- |
| VERSION | V2 identification |
| VOLTAGE / DIAG | Voltage average, min, max, latest, freshness, sample count and gaps |
| THRESHOLDS | Active configuration, revision, fault status and storage error |
| FAULT | Same configuration and fault status |
| THRESHOLDS SET 1800 2500 800 10 | Example: assert ALARM at <=1800 mV, clear to NORMAL at >=2500 mV, suspect wiring below 800 mV after 10 seconds of observed evidence |
| THRESHOLDS SET 1800 2500 0 10 | Disable suspected low-voltage fault detection |
| THRESHOLDS RESET | Restore defaults; fault detection disabled |
| READ / STATUS / ALARM READ / ALARM STATUS / TELEMETRY NOW | Existing FLA1 state reply |
| PING / HELP | Existing commands |

SET syntax: low_mV high_mV fault_below_mV hold_seconds. low >=100, high <=3600, high-low >=100, fault either zero (disabled) or >=50 and at least 100 mV below low; hold 1–60 seconds. All values integers. Settings are validated as a group, written to alternating checksummed flash records and read back before activation. A successful change resets the qualification window; check the SAVED reply and THRESHOLDS again after reboot. A failed save retains active settings. On corrupt records defaults apply and storage_error is exposed if no valid record remains.

Defaults retain V1: <=1800 mV ALARM; >=2500 mV NORMAL; midband retains previous valid classification; fault detection disabled pending calibration. Historical bench readings were 120 V ON ~1100 mV, OFF ~3300 mV. This is an active-low alarm input, not proof of facility power state. No new polarity assumption. Threshold values above are examples, not field calibration.

When enabled, below-fault voltage invalidates state to UNKNOWN immediately after the rolling sample window crosses the threshold, and FAULT shows PENDING until the evidence duration is met, then SUSPECTED. Return to valid voltage requalifies state with existing 400 ms assert / 2 s clear delays. Sampling gaps invalidate evidence; no unsampled interval credited beyond 50 ms. An open floating wire can mimic valid voltage: NOT_DETECTED does not prove wiring integrity. No external resistor means no guaranteed fault detection. A distinct cloud wiring-fault label or notification is **not** implemented: existing FLA1 reports UNKNOWN, never NORMAL on low-voltage fault. Verify server does not clear a prior alarm on UNKNOWN before service.

## Calibration / acceptance
With isolated low-voltage bench source and mains disconnected, verify each board against a meter at several voltages, especially the two operating levels and suspected fault region. Then test the actual isolated interface in both operating states and unplugged under safe de-energized conditions. Record several VOLTAGE windows for each state; enable a fault threshold only if there is useful separation. Reconnect and verify alarm recovery, normal recovery, reboot persistence, PKI admin authorization, rejected malformed settings, BLE and RF receipt. Confirm the RAK battery telemetry remains sane. Keep existing local alarm independent and do not commission on software tests alone.

## Protocol and download
Existing 24-byte FLA1 binary, PKI directed heartbeat/change/boot, READ reply syntax, 16-event FIFO, 5-minute NORMAL and 1-minute ALARM/UNKNOWN intervals retained. No gateway, database or alert changes. Separate verified packages are published only on successful CI:
- [V2 build runs](https://github.com/canyoncountryadventure/firmware/actions?query=branch%3AFishlake-Sentinel-v2)
- [V2 downloads](https://github.com/canyoncountryadventure/firmware/tree/Fishlake-Sentinel-v2/downloads/Fishlake-Sentinel-v2)

Select Seeed or RAK4631 UF2 (USB) or matching intact OTA ZIP (Nordic DFU). Check BUILD manifests and SHA256SUMS. Never factory erase or overwrite bootloader. V1 stays on its original branches; inherited V1 files are not V2. Physical qualification pending.
