# Fishlake Sentinel Seeed V1 (analog D0 revision)

Alarm-only firmware for Seeed XIAO nRF52840 + standard Wio-SX1262 carrier (not BTB or legacy pinout). Based on Seeed HOBO Safe V10 and RAK Fishlake V1. No HOBO, air sensor, custom remote DFU or GPS module is instantiated. Normal BLE and LoRa remain available.

## Analog input
- D0 / A0 / P0.02. No internal or external pull-up. Use a verified isolated output whose instantaneous voltage stays within 0–3.3 V; no mains, neutral or 5 V to radio GPIO. Never use this build on BTB carrier (D0 radio IRQ), or with a GNSS accessory.
- Operator bench observations without resistor: 120 V OFF = 3.3 V, ON = 1.1 V DC average. The waveform and peak voltage are not verified.
- Nominal 5 ms samples, shared locked SAADC, 10-bit, AR_INTERNAL 3.6 V reference. Rolling 40-sample (~200 ms) average <=1800 mV is active, >=2500 mV inactive; between thresholds retains prior classified state. Initial midband and sampler gap >1000 ms reset classification to UNKNOWN until fresh data qualify. Short cooperative scheduler gaps no longer discard the window; qualifying time credits at most 50 ms per actual sample interval to avoid falsely counting unsampled time. The actual 40-sample window duration and alarm latency may increase under load.
- Original 400 ms assertion and 2 s clearing qualification retained, plus averaging latency. 5 min NORMAL, 1 min ALARM/UNKNOWN heartbeat, 16-event RAM FIFO, original 24-byte directed PKI PRIVATE_APP FLA1 packets. raw=0 means filtered active, raw=1 inactive/unresolved (use state for UNKNOWN). No gateway/server protocol changes.
- Node !c22d7fec; gateway !92543130. Preserve existing identity, US LongFast, frequency slot and public keys.

## DMs
VERSION, READ, STATUS, ALARM READ, ALARM STATUS, DIAG, ALARM DIAG, VOLTAGE, ALARM VOLTAGE, PING, HELP, TELEMETRY NOW. Read-only, case-insensitive. DIAG/VOLTAGE show average, window min/max, latest mV, sample count, freshness, age of last sample, maximum observed inter-sample gap, gap reset count and transition count. Thresholds remain 1800/2500 mV. Nominal ADC readings, not calibrated peak capture. Wait 3 seconds between DMs.

## Bench acceptance (no mains)
With isolated detector disconnected, D0 to GND = ALARM; D0 to 3V3 = NORMAL. Power off before rewiring; never short 3V3 to GND. A floating D0 is not a valid test and cannot be assumed NORMAL. Verify voltage diagnostics and both qualified states. Verify isolated detector waveform stays within GPIO limits and has adequate voltage margin under load before connecting. Verify separate Seeed test records and actual alarm transitions before deployment. An open wire or supply failure is not reliably detected; local alarm remains independent. Not a certified alarm controller.

## Downloads
[CI builds](https://github.com/canyoncountryadventure/firmware/actions?query=branch%3AFishlake-Sentinel-Seeed-v1) · [Published files](https://github.com/canyoncountryadventure/firmware/tree/Fishlake-Sentinel-Seeed-v1/downloads/Fishlake-Sentinel-Seeed-v1). Use verified UF2 or intact OTA ZIP through Nordic BLE DFU. Check BUILD.txt says analog D0 timing fix and matches current source commit. Never factory erase. Physical qualification pending.
