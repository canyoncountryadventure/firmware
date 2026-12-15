# Heltec Gateway V21 — indirect sensor polling
Heltec WiFi LoRa 32 V4 OLED (ESP32-S3, PlatformIO heltec-v4). Based on V20 R17 source; physical gateway remains V20 R14 until explicitly upgraded. V21 is a candidate; compile/host-test publication is not field acceptance.

<!-- V21_RELEASE_LINKS_START -->
[Download V21 application BIN](https://github.com/canyoncountryadventure/firmware/raw/refs/heads/Heltec-Gateway-v21/downloads/Heltec-Gateway-v21/Heltec-Gateway-v21-12-15-26-r14.bin) · [Companion ZIP](https://github.com/canyoncountryadventure/firmware/raw/refs/heads/Heltec-Gateway-v21/downloads/Heltec-Gateway-v21/Heltec-Gateway-v21-12-15-26-r14.zip) · [BUILD.txt (SHA-256 and exact source)](https://github.com/canyoncountryadventure/firmware/raw/refs/heads/Heltec-Gateway-v21/downloads/Heltec-Gateway-v21/BUILD.txt) · [CI run](https://github.com/canyoncountryadventure/firmware/actions/runs/49641079693)
<!-- V21_RELEASE_LINKS_END -->


## R12 command compatibility correction (December 8, 2026)

Candidate: South Cottonwood (!636eb002) uses bare `READ` for its MX2001 on every scheduled, rescue and indirect one-time level request. `WATER READ` remains the ultrasonic command. On RAK Water V11/V12, targeted HOBO reads are gated by a locked secondary logger; a single MX2001 may ignore `READ MX2001`. Pack Creek, Mill Creek, Small Seed and Castleton retain typed `READ MX2001` first, use bare `READ` on the second attempt, then return to the typed command on the third. The gateway's strict level parser must still accept a valid MX2001 response; a pH/temperature-only reply cannot satisfy that phase. MX2501 remains `READ MX2501`; Matheson and temperature-only radios retain `READ`. Optional AIR, battery, schedule IDs, sensor masks, phase order, timeouts, NVS and upload routes are unchanged. Exact command, phase, node and attempt are recorded in gateway serial logs. Profiles are compiled into this release, not cloud-editable. No field-radio flash required. CI exercises the actual command helper across station IDs; field verification must confirm both South Cottonwood streams and no regression on other nodes. Until the new manifest and CI links below are published, the downloadable binary remains the previous verified publication; publication is not proof of OTA installation.

## Send from any compatible mesh radio
Open a **direct message to Heltec Hub !a35a4bf4**. Use the shared LongFast network; gateway accepts decoded direct DM channels 0 and 1, not broadcasts. Commands are case insensitive. No arbitrary command forwarding: only known station IDs and supported measurement commands are accepted. An initial queued acknowledgment is not a measurement. V21 sends a final RESULT to the requesting node on its original channel, with OK, PARTIAL or TIMEOUT and readings admitted to the upload queue; cloud receipt is separate. Text replies match node and sensor phase; battery uses a typed device-metrics request and matching request ID. No unsupported variable is fabricated.

| Station / alias | Node number | Supported one-time POLL suffixes |
|---|---:|---|
| Pack Creek / PACK | 1949224949 | STAGE, WATER_TEMP, PH, HOBO, WATER, ALL, BATTERY, FLOW |
| Mill Creek at Power Dam / MILL | 1222051909 | STAGE, WATER_TEMP, PH, HOBO, BATTERY, FLOW |
| Small Seed / CV1 | 1683604927 | STAGE, WATER_TEMP, PH, HOBO, BATTERY, AIR* |
| Castle Creek at Castleton / CV3 | 647393146 | STAGE, WATER_TEMP, PH, HOBO, BATTERY, AIR* |
| DYP01 / CV2 | 1439303287 | WATER, STAGE, BATTERY |
| South Cottonwood / CC01 / DYP02 | 1668198402 | WATER, STAGE, BATTERY |
| Matheson | 2004386937 | READ, STAGE, WATER_TEMP, BATTERY |
| Cottonwood Relay / CC02, Hidden Valley, Fishlake Hightop, Thousand Lake Mountain, Mom's Radio | 2425602407, 3044869407, 1577197109, 2650172798, 4241345683 | TEMP, BATTERY |
| Whitepine, Cliff Sensor | 3943979587, 3388602087 | BATTERY |

*AIR requires compatible Seeed firmware and connected AHT sensor. TEMP on a relay means its logger temperature, not necessarily air. Battery requires device telemetry support. Capability is not a guarantee of reachability or installed sensor. Historic South Cottonwood node 1695962694 is excluded from new polls.

Examples: `POLL PACK PH`, `POLL CV3 HOBO`, `POLL MATHESON STAGE`, `POLL DYP01 WATER`, `POLL CV1 AIR`, `POLL WHITEPINE BATTERY`. Also accepts MX2001/MX2501 and READ ALL. HOBO = stage/water temperature + pH probe temperature/pH. ALL on Pack = both HOBOs plus ultrasonic, not battery/air. WATER = distance; stage only if calibrated. FLOW requests stage, not a radio-measured cfs value; the dashboard derives discharge using its applicable rating curve. No valid rating/calibration means no valid flow. Local Moab gateway AHT20/PMS5003 uses `AQ READ` / `AQ AUTO 60`, not a remote POLL.

## Recurring and missed-transmission polling
Monitor > System Administration > DM polling. Four scheduled slots; first poll after revision applies, then selected interval from cycle start. `SCHED 1 CV3 1HR HOBO` is equivalent; `SCHED STATUS`. Scheduled intervals 15/30/45/60/180/360/720/1440 minutes. Rescue intervals 15/30/45/60/360/720/1440. `AUTO DM PACK 1HR` and `AUTO DM STATUS` are independent of recurring polling. Battery/environment telemetry must not satisfy an MX2001 or pH deadline. V21 keeps independent watches for Pack, Mill, CV1 and CV3. New South Cottonwood rescue defaults OFF on migration. Existing user settings migrate from legacy keys into separate V21 NVS keys. Manual request occupies one slot; busy requests get a retry message. Poll phases run serially with bounded retries; targeted dual logger responses may take several minutes. Do not repeatedly send duplicate requests. Dashboard distinguishes desired revision, applied revision, success per stream and partial/timeout. New schedule types gated on V21 confirmation; older firmware can still obtain OTA and legacy configuration. Clear V21-only scheduled modes before rolling back.

## Validation and rollback
Before approval: verify published BUILD.txt and SHA-256; confirm gateway heartbeat reports heltec-v21-poll and poll_protocol 21. Test one-time POLL from another radio, each station's installed sensors, typed battery, optional AIR, wrong destination, timeout and both HOBOs; verify received packets and actual dashboard records. Confirm saved CV3 schedule survives reboot. No radio flash or OTA approval is implied by publishing. Rollback: [V20 R14 verified-running BIN](https://raw.githubusercontent.com/canyoncountryadventure/firmware/33f9a6693e23ff903919ba645ccbb11e6a11eb37/downloads/Heltec-Gateway-v20/Heltec-Gateway-v20-12-07-26-r14.bin). Preserve bootloader, partition layout, NVS and Wi-Fi. See [V20 hardware and OTA instructions](https://github.com/canyoncountryadventure/firmware/tree/Heltec-Gateway-v20).

### South Cottonwood dual-sensor candidate
The next verified publication adds `POLL CC01 MX2001`, `POLL CC01 WATER`, `POLL CC01 BOTH`, and independent 60-minute rescue watches controlled by `AUTO DM CC01 1HR`. The existing R2 image does not provide MX2001 polling. Do not approve until CI and the published BUILD.txt hash are verified. Older rating and node !65165646 remain archived.

## December 15 Mill Creek replacement candidate

Radio long name **Mill Creek at Power Dam**, short name **MILL**. Former CWR2 `!48d70845` (1222051909) replaces `!4aab9211` at Power Dam. Both MX2001 and MX2501 independent missed-TX watches retain their existing slot indices; `POLL MILL HOBO`, stage and pH commands now target the replacement. No ultrasonic. `POLL MILL CREEK AT POWER DAM HOBO` and `POLL MILL HOBO` are equivalent. The retired CWR2 alias no longer targets the station. The watershed server aliases the physical ID to the existing logical station for rating/history. Do not approve OTA until the linked build manifest identifies this source revision and CI passes. Verify both sensor streams and gateway heartbeat after installation. The previous download remains the last verified publication until CI replaces the links above.

## SPRK spare radio — private passive battery only

`SPRK` (`!4aab9211`, 1252758033), formerly Mill Creek, is **not** a sensor polling target. It accepts unsolicited Meshtastic device battery/voltage telemetry only; does not request or forward environmental or HOBO measurements from SPRK. Its private dashboard series has a separate non-radio logical key, so Mill Creek’s historical stage, pH, discharge, and rating data remain intact. Do not schedule or send AUTO/POLL commands to SPRK. The download links above remain the last verified publication until the next candidate passes all build and compatibility checks.
