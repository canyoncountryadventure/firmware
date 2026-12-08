# Heltec Gateway V20 — PMS5003 + AHT20 wired air monitoring

## South Cottonwood replacement — December 7, 2026 MST

- Active station: **South Cottonwood**, former DYP 2, RAK4631/DYP-A08, `!636eb002` (1668198402). Private view only; automatic 60-minute telemetry continues via the existing DYP ingestion path in `cces-monitor`. No R14 rescue-poll or scheduled-DM support is claimed for this node.
- Retired station: **South Cottonwood (historical)**, `!65165646` (1695962694), destroyed in the flash flood. Preserve all 581 original telemetry rows and the original version 2 rating and two field points (0.85 ft → 6.6 cfs; 7.8 ft → 4,000 cfs). The old radio is blocked from new dashboard polling schedules and native ingestion is paused. Archive is private; no old observations are copied to the new node.
- Reassignment cutoff: 2026-12-08 01:52:26 UTC (December 7, 6:52:26 PM MST). Pre-cutover DYP2 bench/previous-site observations are retained in the DYP database but excluded from the new creek record. The Castle Valley Diversion station remains, with the DYP2 link removed.
- Replacement rating: `creek_stations.rating_curve` is NULL; no calibration points for 1668198402. New field points belong to this node's separate `creek_rating_measurements` record. Only explicitly valid calibrated DYP stage is converted to feet; discharge remains unavailable until a new active rating exists. Raw distance is not stage. The original rating never transfers to the replacement. The historical view defaults to 90 days to include the old record.
- Dashboard, registry, private API filters and monitoring source were updated. No radio flash, physical radio-name change, or external partner export expansion was performed. Existing archived partner-share scope is unchanged. Native watershed alert rules do not yet evaluate the separate DYP feed; no replacement notification rule was enabled.

## Station identity update — December 7, 2026 (MST)

| Current display name | Previous display name | Node ID | Decimal node number |
| --- | --- | --- | ---: |
| Castle Creek at Castleton | Castle Valley 3 | `!26966f7a` | 647393146 |
| Small Seed | Castle Valley 1 | `!6459c5bf` | 1683604927 |
| DYP01 | Castle Valley 2 | `!55ca0677` | 1439303287 |

Display names changed only; node identity, telemetry history, rating configuration, polling modes and intervals, and public/private visibility remain unchanged. Existing Heltec V20 R14 radio command aliases such as `CV3` remain valid; use `POLL CV3 READ ALL` or `SCHED 1 CV3 1HR HOBO` as documented. The rename does not require a firmware flash. The Castle Valley client/workspace and Castleton site name are unchanged.

**Documentation updated December 7, 2026 (MST). Hardware: Heltec WiFi LoRa 32 V4 OLED / ESP32-S3, PlatformIO `heltec-v4`. Not the TFT board.**

**Current application-only release R14; verified running on Moab Heltec on December 7, 2026 (MST). R13, R10 and R1 are historical releases.** The operator received `AQ V20` replies with valid AHT20 temperature/humidity and PMS5003 frames, including a clear particle response and subsequent decline. These observations confirm basic sensor operation, not calibration or a completed endurance test. Native Cloudflare ingestion and the private Moab dashboard were deployed December 2. The first automatic wired upload has not yet been confirmed in this documentation.

[All versions and hardware selection](https://github.com/canyoncountryadventure/firmware/blob/field-self-recovery-v2/README.md) · [V19 scheduling reference](https://github.com/canyoncountryadventure/firmware/tree/Heltec-Gateway-v19)

## Exact release downloads

<!-- V20_RELEASE_LINKS_START -->
[Download V20 application BIN](https://github.com/canyoncountryadventure/firmware/raw/refs/heads/Heltec-Gateway-v20/downloads/Heltec-Gateway-v20/Heltec-Gateway-v20-12-07-26-r16.bin) · [Companion ZIP](https://github.com/canyoncountryadventure/firmware/raw/refs/heads/Heltec-Gateway-v20/downloads/Heltec-Gateway-v20/Heltec-Gateway-v20-12-07-26-r16.zip) · [BUILD.txt (SHA-256 and exact source)](https://github.com/canyoncountryadventure/firmware/raw/refs/heads/Heltec-Gateway-v20/downloads/Heltec-Gateway-v20/BUILD.txt) · [CI run](https://github.com/canyoncountryadventure/firmware/actions/runs/47964298088)
<!-- V20_RELEASE_LINKS_END -->

R14 is the current CI-compiled application-only release. Exact source `41b5a58fa99260f0567e2b99a444f7d66b7d93a9`; BIN SHA-256 `8e15434802aceff2820da82b0ac9a080de594a9bd173caaac2a21fdf539d8a8c`; companion ZIP SHA-256 `2a8ccbab78db4b4a58ace349cf0700698e2965d37bb6a17884aae48a30f13081`. R14 includes the CV3 targeted polling modes and accepts `POLL CV3 READ ALL` as the dual-HOBO alias. Internal build marker: `heltec-v20-cv3`; cloud compatibility identity: `HELTEC-GATEWAY-V14`.

The pinned R1 links below are retained as the prior local-flash and rollback reference.

| File | Purpose |
| --- | --- |
| [Heltec-Gateway-v20-12-02-26-r1.bin](https://raw.githubusercontent.com/canyoncountryadventure/firmware/3dd70821611a27a32c5c8013d94bdcb4913b46b0/downloads/Heltec-Gateway-v20/Heltec-Gateway-v20-12-02-26-r1.bin) | Application image for the existing gateway OTA loader |
| [Companion ZIP](https://raw.githubusercontent.com/canyoncountryadventure/firmware/3dd70821611a27a32c5c8013d94bdcb4913b46b0/downloads/Heltec-Gateway-v20/Heltec-Gateway-v20-12-02-26-r1.zip) | Companion files; not a Nordic BLE DFU ZIP |
| [BUILD.txt](https://raw.githubusercontent.com/canyoncountryadventure/firmware/3dd70821611a27a32c5c8013d94bdcb4913b46b0/downloads/Heltec-Gateway-v20/BUILD.txt) | Exact source, build run and SHA-256 |
| [Passing build 47030754359](https://github.com/canyoncountryadventure/firmware/actions/runs/47030754359) | Build/package evidence |

Application: **2,269,632 bytes**, SHA-256 `3f52a95388dad5345e1cb61c3d5313f99f8e29131714ba975ecda4214c2f3d11`. Source: `da6635244c88c263d671fbb5771e80445378d1df`. Links are pinned to the publication commit.

## What changed and what carries forward

V20 adds local PMS5003 serial particulate readings and AHT20 I2C air temperature/relative humidity, AQ DMs and optional direct cloud uploads. It retains V19 elapsed-time missed-transmission polling, saved station enable/interval settings, four explicit recurring schedule slots, seven targeted polling modes, Cloudflare watershed uploads, independent sensor 1/2 routing, watchdog/network recovery, TLS safeguards and the existing OTA loader.

The **saved per-station Auto DM interval** remains the expected reporting interval for rescue polling. A valid automatic sensor report restarts that sensor's timer. A missed deadline queues rescue on service passes, subject to radio spacing/other work. Battery telemetry does not restart sensor timers. No top-of-hour wait or extra one-hour minimum. Mill Creek MX2001 and MX2501 have independent missed-transmission rescue watches. Other MX2501 readings remain manual or scheduled unless a future release adds a dedicated rescue watch. `AQ AUTO` controls the local wired upload cadence, independently of remote station Auto DM settings.

## Wiring

| Sensor connection | Heltec OLED V4 connection |
| --- | --- |
| PMS5003 pin 1, VCC | 5 V USB supply |
| PMS5003 pin 2, ground | GND |
| PMS5003 pin 4, RX | GPIO6, gateway TX |
| PMS5003 pin 5, TX | GPIO47, gateway RX |
| AHT20 VCC / GND | 3.3 V / GND |
| AHT20 SDA / SCL | GPIO17 / GPIO18, existing OLED I2C bus |

PMS5003 uses Serial2 at 9600 baud, 8N1; GPS retains Serial1. Leave the stock serial module disabled. GPIO4 is not the PMS receive connection. Insulate unused sensor wires and check connector orientation with power removed. AHT20 address is 0x38. PMS stays continuously powered; turning AQ uploads off does not stop its fan or sampling.

## DM commands — send to Heltec Hub

| Command | Result |
| --- | --- |
| `AQ READ` | Cached fresh PM, temperature, humidity, frame count, upload interval and UART state |
| `AQ STATUS` | Same summary as AQ READ |
| `AQ DIAG` | Same summary; not a separate reset/health diagnostic |
| `AQ AUTO 60` | Save an hourly cloud upload interval |
| `AQ AUTO 5` | Save a five-minute upload interval |
| `AQ AUTO 1` … `AQ AUTO 60` | Save 1–60 minutes; numeric minutes only |
| `AQ AUTO OFF` | Stop AQ uploads; continue sensor sampling and other gateway traffic |

Default AQ upload interval is OFF. The saved setting survives normal reboot. **For the operator's requested hourly reporting, use `AQ AUTO 60`.** This is elapsed timing, not a promise of transmission on the clock hour. `AQ READ` is a radio text response; it does not itself insert a cloud observation.

Inherited examples: `AUTO DM STATUS`, `DM STATUS MILL`, `AUTO DM PACK 1HR`, `AUTO DM MILL OFF`, `POLL MILL READ`, `POLL PACK BOTH`, `SCHED STATUS`. See V19 for accepted station aliases, interval tokens and scheduling limits.

## Readings, units and timing

- PMS frames are received continuously; the sensor determines its output cadence. The counter counts accepted frames after a 30-second startup stabilization period, not DMs or cloud uploads. Frame length, checksum and sensor error status are validated.
- PM1 / PM2.5 / PM10 are atmospheric mass concentrations in **µg/m³** for nested particle-size fractions. They are not three independent size bins and should not be added together. Zero is a valid reported value; it is distinct from unavailable. These snapshots are not AQI or hourly averages.
- AHT20 acquisition starts about every 10 seconds, followed by a nonblocking conversion wait of at least 100 ms. It reports air temperature and relative humidity. AQ DM temperature is currently **°C**; the **Moab website, chart and CSV temperature are °F**.
- Freshness limits are 15 seconds for PM and 30 seconds for AHT. Invalid or stale instruments are omitted/unavailable. One valid instrument can upload without the other.
- AQ is optional, lower-priority traffic: a busy upload queue can skip a scheduled AQ report. This is not a lossless sensor logger; hourly uploads are snapshots, not an average of every frame.

## Cloudflare and Moab display

Native ingest accepts `type: air_quality` from Moab node **2740603892 / !a35a4bf4**, with payload source `heltec_wired`. Fields are `temperature_c`, `relative_humidity`, `pm1_ug_m3`, `pm25_ug_m3`, `pm10_ug_m3`; six cumulative particle counts per 0.1 L can also be retained. Partial instrument groups and genuine zeros are preserved. Temperature remains Celsius in storage and is converted for display/export.

Moab shows wired AHT20 temperature in °F, humidity in %, and all three PM concentrations in µg/m³, with observation times, selectable charts, recent measurements and CSV. The current temperature does not fall back to the old HOBO. HOBO history remains separately labeled and chart lines do not join the two instruments. Moab stays private. Backend/display validation passed 29 relevant tests; live assets, privacy and production health were checked. Device-to-cloud AQ acceptance still requires the first real automatic upload.

## Local Wi-Fi update from Windows / VS Code

Use this application-only method on the existing configured Heltec with its CCA loader. Substitute its current LAN IP if it differs.

```powershell
py -m pip install --upgrade meshtastic
Set-Location C:\HeltecUpdate
Invoke-WebRequest -Uri "https://raw.githubusercontent.com/canyoncountryadventure/firmware/33f9a6693e23ff903919ba645ccbb11e6a11eb37/downloads/Heltec-Gateway-v20/Heltec-Gateway-v20-12-07-26-r14.bin" -OutFile ".\Heltec-Gateway-v20-12-07-26-r14.bin"
$aqFirmwareHash = (Get-FileHash ".\Heltec-Gateway-v20-12-07-26-r14.bin" -Algorithm SHA256).Hash
if ($aqFirmwareHash -ne "8e15434802aceff2820da82b0ac9a080de594a9bd173caaac2a21fdf539d8a8c") { throw "Firmware checksum mismatch" }
py -m meshtastic --host 192.168.1.147 --ota-update ".\Heltec-Gateway-v20-12-07-26-r14.bin"
```

Create `C:\HeltecUpdate` first if it does not exist. The CLI starts the hash-approved loader over TCP4403 and transfers through the gateway's custom OTA flow on TCP3232. This is **not Arduino espota.py**. Pause competing cloud OTA attempts during the local transfer. Use the application BIN; preserve NVS, identity/PKI, Wi-Fi, channels, calibration, partition layout and the independent CCA_PULL_1 loader. Never factory erase to perform this update.

The retained `HELTEC-GATEWAY-V14` string is a compatibility identity. The cloud `applied=` field records the last signed cloud deployment and can remain V19 after a manual local Wi-Fi flash. Identify this manual V20 installation through its verified downloaded file and `AQ V20` reply; the old applied label alone is not proof of a failed update.

## Acceptance and rollback

Check existing station telemetry, saved watches/slots, DM responsiveness, Wi-Fi, OLED, uptime and reset reasons, then `AQ READ` and hourly upload receipt. PM response and valid AHT values have been observed; long-duration stability, reference calibration, sensor-disconnect behavior and sustained device-to-cloud AQ reporting remain unverified. An app disconnect or startup graphic alone is not sufficient to classify a reset; compare gateway uptime and reset diagnostics.

[Exact V19 rollback BIN](https://raw.githubusercontent.com/canyoncountryadventure/firmware/aa910202d4471aa591d7acab89eaaaa9e8eef73f/downloads/Heltec-Gateway-v19/Heltec-Gateway-v19-12-02-26-r1.bin) · [V19 checksums](https://raw.githubusercontent.com/canyoncountryadventure/firmware/aa910202d4471aa591d7acab89eaaaa9e8eef73f/downloads/Heltec-Gateway-v19/BUILD.txt). V19 retains the new missed-transmission scheduler but does not read the two wired AQ sensors. V18 additionally restores the older clock-aligned rescue behavior. Reconcile authorized OTA state before any planned rollback.

## Station targets and validation (Dec. 7)

**Current configuration snapshot (December 7, 18:30 MST):** R14 verified boot, config 49, CV3 temperature-only rescue enabled at 60 minutes. Cloud schedule revision 8 saved Slot 1 for CV3 All HOBOs (mode 5, node 647393146, 60 minutes); the last device report still showed revision 7. That is saved, not yet confirmed applied. MX2001 0.67 ft and MX2501 pH 8.40 were received via Heltec DM at 17:01 and 17:00 MST respectively. Those observations do not establish automatic scheduled success. Gateway reported queue depth 0 and HTTP 200. Preventive reboot control was 168 hours at that check; this is configurable, not the Nordic station's 12-hour reboot.

### Cloud-only recurring polling (no second radio required)

Open [Monitor](https://monitor.canyoncountryecological.com/) as an administrator, navigate to DM polling, and use **Additional scheduled DM polls**. Select Castle Valley 3 · Seeed, 1 hr, All HOBOs in an unused slot; save. Equivalent radio command: `SCHED 1 CV3 1HR HOBO`. Wait for device and cloud schedule revisions to agree. A newly applied changed slot starts immediately when the radio scheduler is available, then measures its next interval from cycle start. It sends targeted `READ MX2001` followed by `READ MX2501`; each phase may retry or time out. Verify both readings and the slot's reported request/reply status, not just the saved revision. Current CV3 rescue monitors environmental temperature; regular temperature packets do not prove stage/pH freshness. Scheduled HOBO polling is independent of rescue and is the workaround until independent CV3 logger rescue watches are implemented. All HOBOs does not request ultrasonic.


| Gateway choice | Radio | One-time/scheduled commands | Missed-transmission rescue |
| --- | --- | --- | --- |
| Mill Creek / Power Dam | RAK `!4aab9211` (`1252758033`) | `MX2001`, `MX2501`, `HOBO` (both); no ultrasonic | Independent MX2001 and MX2501, each 60 minutes with the saved Mill Creek interval |
| Castle Valley 1 | Seeed `!6459c5bf` (`1683604927`) | `MX2001`, `MX2501`, `HOBO` (both) | MX2001 only when enabled; no Mill Creek rescue is sent here |
| Castle Valley 2 | RAK `!55ca0677` (`1439303287`) | `WATER READ` only | OFF by default; enable with an explicit interval |
| Castle Valley 3 | Seeed `!26966f7a` (`647393146`) | Primary `READ`/`TEMP` (MX2201/MX2203 or assigned primary), targeted `MX2001`, targeted `MX2501`, `HOBO` (MX2001 + MX2501 when those models are assigned); no ultrasonic | Existing temperature watch retained; additional logger modes are manual or explicitly scheduled |
| Pack Creek | RAK `1949224949` | Ultrasonic, MX2001, MX2501, all sensors | Existing water and MX2001 watches unchanged |
| DYP 2 | RAK `!636eb002` | Existing configuration | Unchanged |

Examples sent as a direct message to Heltec: `POLL MILL MX2001`, `POLL MILL MX2501`, `POLL MILL HOBO`, `POLL CV1 MX2001`, `POLL CV1 MX2501`, `POLL CV1 HOBO`, `POLL CV2 WATER`, `DM STATUS MILL`, `DM STATUS CV1`, `DM STATUS CV2`, `AUTO DM CV2 1HR`, `AUTO DM CV2 OFF`. `SCHED 1 CV1 1HR MX2501` and `SCHED 2 CV2 1HR WATER` configure recurring slots only if requested; slots 2–4 were OFF when revision 8 was saved on December 7; inspect live status before changing an occupied slot. DM commands are case-insensitive. `HOBO` runs both targeted reads in sequence.

On upgrade, the old saved Mill Creek watch at slot 3 retains its enable state and interval for the replacement node. The new Mill Creek pH watch inherits that state and interval. Castle Valley 1 retains its independent cloud override; Castle Valley 2 remains OFF until explicitly enabled. A successful MX2501 automatic PH1 packet resets only its pH deadline; DM replies never count as automatic reports. The Cloudflare gateway snapshot must accept the new 14-watch layout so the control page can display the actual node numbers and modes.

### Castle Valley 3 Seeed polling extension

**Remote one-time poll from another radio:** Connect your phone to CV1 (or another mesh radio), open the direct chat with **Moab Heltec `!a35a4bf4` (`2740603892`)**, and send `POLL CV3 HOBO` or `POLL CV3 READ ALL`. These are equivalent two-logger requests; `POLL CV3 MX2001` and `POLL CV3 MX2501` request either logger separately. A bare `READ ALL` is a command to the radio in the current chat, not to the Heltec poll controller. The Heltec queues a request to CV3, acknowledges on the same decoded direct-message channel, and uploads accepted readings to the Castle Valley 3 dashboard. The acknowledgment means **queued**, not that the remote sensor has replied. R14 accepts decoded direct control DMs addressed to Heltec on channel 0 or 1, whether the Meshtastic stack marks them as PKI or channel-encrypted. It still rejects broadcasts, messages addressed to another radio, and unrelated chat. R13 does not include this field-routing and acknowledgment fix; use R14.

R13 passed CI for the CV3 targeted MX2001/MX2501/HOBO modes. The dashboard and Cloudflare schedule validator were deployed with the same radio mapping. R10 lacks these CV3 choices.

`CV3` and `CASTLE VALLEY 3` both resolve to Seeed `!26966f7a` (`647393146`); the legacy `SEED RELAY 1` alias remains for old commands. `POLL CV3 TEMP` (or `POLL CV3 READ`) sends plain `READ` to the assigned primary HOBO; MX2201/MX2203 temperature replies stay environmental temperature. `POLL CV3 MX2001` targets an assigned MX2001 and retains its stage plus temperature; `POLL CV3 MX2501` targets the assigned secondary pH logger. `POLL CV3 HOBO` sends targeted MX2001 then MX2501 reads and succeeds fully only if those two models are assigned. For an MX2201/MX2203 primary plus MX2501 secondary, use separate TEMP and MX2501 choices. Recurring examples are `SCHED 1 CV3 1HR TEMP`, `SCHED 1 CV3 1HR MX2001`, `SCHED 1 CV3 1HR MX2501`, or `SCHED 1 CV3 1HR HOBO`; the current four slots are preserved unless explicitly changed. These modes require the Seeed to run a compatible dual-HOBO application and to have the actual logger MACs assigned. Seeed HOBO Safe V9 has a primary and a secondary logger slot; it cannot hold three distinct HOBO loggers simultaneously. The gateway's existing CV3 missed-transmission watch continues to monitor the primary temperature stream, not a new MX2501 rescue stream. A December 7 Meshtastic `READ ALL` reply from CV3 confirmed MX2001 `D5:9C:23:C1:AE:7D` (0.67 ft, 39.5 °F) and MX2501 `E4:62:55:EF:45:37` (pH 8.39, 40.35 °F, −90.44 mV) at 15:08 MST. That confirms the two assigned logger responses, not the installed Seeed firmware version or automatic cloud delivery. The new gateway routes both automatic PH1 and targeted MX2501 DM replies to the watershed pH ingest; the backend accepts CV3 pH only from the observed MX2501 MAC. Confirm `VERSION` and a fresh pH record after gateway deployment.

Historical R13 installation: R13 identifies itself as `heltec-gateway-v20-cv3` in gateway status and `build=heltec-v20-cv3` in the cloud heartbeat. At 15:42 MST, a fresh gateway heartbeat showed uptime 29 seconds, configuration 46, `applied=heltec-v20-r13-20261207`, loader ready and phase 3. The simultaneous 14-watch report retained Mill Creek MX2001 and MX2501 on node 1252758033, both ON at 60 minutes; Castle Valley 1 MX2001 node 1683604927 ON at 60 minutes; Castle Valley 2 water node 1439303287 OFF; Castle Valley 3 primary temperature node 647393146 OFF. All four recurring poll slots remained OFF. The one-time OTA approval was disabled in configuration 47 after this verified reboot. A follow-up at 15:47 MST confirmed uptime 330 seconds, configuration 47, loader phase 4 verified boot and zero pending OTA attempts. The fresh 14-watch snapshot retained the same targets, enabled states and four OFF recurring slots. The following R10 history is retained for comparison. The retained `HELTEC-GATEWAY-V14` wire label describes the health schema and is not the installed release version. At 08:53 MST the Moab gateway reported uptime 33 seconds, configuration 44, `applied=heltec-v20-r10-20261207`, and a fresh 14-watch snapshot. Mill Creek slots 3 (MX2001) and 12 (MX2501) both targeted 1252758033, enabled at 60 minutes. Castle Valley 1 slot 11 targeted 1683604927 with MX2001 rescue disabled; Castle Valley 2 slot 13 targeted 1439303287 with water rescue disabled. The four recurring schedule slots were OFF. A follow-up at 09:03 MST confirmed uptime 631 seconds, config version 45, `phase=4` verified boot and zero pending OTA attempts. The new 14-watch snapshot still targeted Mill Creek MX2001 and MX2501 to 1252758033 at 60 minutes; Castle Valley 1's MX2001 watch was ON at 60 minutes from its separate saved cloud rule; Castle Valley 2 WATER remained OFF. All four recurring slots remained OFF. The one-time OTA approval was disabled after installation. Firmware release files are ESP32-S3 application images; the loader, node identity and station firmware are separate.
