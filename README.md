# Fishlake Sentinel Seeed V1

Alarm-only firmware for the Seeed XIAO nRF52840 + standard Wio-SX1262 carrier (not BTB or legacy pinout). Based on Seeed HOBO Safe V10 hardware support and the corrected RAK Fishlake V1 alarm module. No HOBO, air sensor, custom remote DFU or GPS module is instantiated in this build. Normal BLE and LoRa remain available.

## Setup
- Input: **D0** (board silk label), active LOW, internal pull-up. D0 is not a radio pin on the standard carrier; do not attach the GNSS board or a button. Never use this image on a BTB carrier where D0 is the radio interrupt. Use an isolated 3.3 V-compatible output; no mains/5 V to GPIO. Bench-test with D0-to-GND jumper only.
- Node !c22d7fec (3257761772); gateway !92543130. Preserve existing mesh identity, US region, LongFast, matching frequency slot and exchange public keys before testing.
- Same 5 ms sampling, 400 ms assertion, 2 s clear, 5 min NORMAL / 1 min ALARM or UNKNOWN reporting, 16-event RAM FIFO and directed PKI 24-byte PRIVATE_APP FLA1 format as RAK V1. Mesh ACK is not cloud receipt. No public chat broadcast.
- DMs: VERSION, READ, STATUS, ALARM READ, ALARM STATUS, DIAG, ALARM DIAG, PING, HELP, TELEMETRY NOW. Direct commands on channel 0/1 as in Moab V20. No remote configuration or shutdown.
- Test no mains: open D0 = NORMAL after qualification; jumper D0 to GND = ALARM; remove jumper = NORMAL. Verify gateway status and separate Seeed test records.

## Downloads
[CI builds](https://github.com/canyoncountryadventure/firmware/actions?query=branch%3AFishlake-Sentinel-Seeed-v1) · [Published files](https://github.com/canyoncountryadventure/firmware/tree/Fishlake-Sentinel-Seeed-v1/downloads/Fishlake-Sentinel-Seeed-v1). Use verified UF2 over USB bootloader or intact OTA ZIP through Nordic BLE DFU. Never factory erase. Verify manifest and checksum. Physical testing pending. Local panel alarm remains independent; a broken input can look normal and this system is not a certified alarm controller.
