# Heltec Gateway V20 — wired air quality (PMS5003 + AHT20)

**Status: candidate source; CI publication required, no physical acceptance yet.** Based on installed V19 missed-transmission rescue. OLED Heltec WiFi LoRa 32 V4 only; not TFT. No changes to V19 Auto DM/watch slots, OTA loader, network, or field radio firmware. AQ automatic cloud upload defaults OFF until receiver support is verified.

## Downloads
<!-- V20_RELEASE_LINKS_START -->
[Download V20 application BIN](https://github.com/canyoncountryadventure/firmware/raw/refs/heads/Heltec-Gateway-v20/downloads/Heltec-Gateway-v20/Heltec-Gateway-v20-12-02-26-r1.bin) · [Companion ZIP](https://github.com/canyoncountryadventure/firmware/raw/refs/heads/Heltec-Gateway-v20/downloads/Heltec-Gateway-v20/Heltec-Gateway-v20-12-02-26-r1.zip) · [BUILD.txt (SHA-256 and exact source)](https://github.com/canyoncountryadventure/firmware/raw/refs/heads/Heltec-Gateway-v20/downloads/Heltec-Gateway-v20/BUILD.txt) · [CI run](https://github.com/canyoncountryadventure/firmware/actions/runs/47030754359)
<!-- V20_RELEASE_LINKS_END -->

## Wiring
| Sensor | Heltec OLED V4 |
|---|---|
| PMS5003 pin 1 VCC | 5 V USB supply |
| PMS5003 pin 2 ground | GND |
| PMS5003 pin 4 RX | GPIO6 (gateway TX) |
| PMS5003 pin 5 TX | GPIO47 (gateway RX) |
| AHT20 VCC/GND | 3.3 V/GND |
| AHT20 SDA/SCL | GPIO17/GPIO18 (existing OLED I2C bus) |

Do not connect PMS5003 TX to GPIO4 (existing secondary I2C). Insulate unused wires. UART 9600 8N1 on Serial2; leave stock serial module disabled; GPS retains Serial1. PMS stays continuously powered. AHT20 address 0x38. Check supply and connector orientation before power.

## Commands
- `AQ READ`, `AQ STATUS`, `AQ DIAG`: cached fresh sensor values or unavailable, valid PM frame count, UART state and interval.
- `AQ AUTO 1` through `AQ AUTO 60`: persist upload cadence in minutes, only enable after compatible backend is deployed.
- `AQ AUTO OFF`: disable AQ cloud uploads without disabling other gateway traffic.

The PMS decoder checks frame header, length, checksum and error byte, reports atmospheric PM1/2.5/10 in µg/m³ and six cumulative counts per 0.1 L. Discards first 30s. AHT20 CRC and calibration/busy checks; invalid/stale sensors omitted. PM snapshot is not an hourly mean or official AQI. No blocking fan warmup; UART service bounded per pass. Existing OLED Wire bus is not reconfigured. AQ upload skipped when queue busy; no optional AQ retry delaying legacy jobs. I2C transaction latency and actual radio responsiveness require bench testing; no watchdog changes.

## Acceptance / OTA
Use published application BIN only via existing signed OTA flow; do not factory erase. Stage only after all inherited and new CI checks pass. Verify applied V20 version, existing telemetry, watches, schedule, Wi-Fi and OTA state. After fan stabilizes send AQ READ; verify temperature/humidity and PM against known conditions. Verify no changes to OLED and no sensor-disconnect-induced gateway failure. AQ cloud integration requires receiver/schema/UI acceptance before enabling AUTO. No dashboard release claimed here.

Rollback: [V19 release and checksums](https://github.com/canyoncountryadventure/firmware/tree/Heltec-Gateway-v19/downloads/Heltec-Gateway-v19). Keep V19 branch unchanged.
