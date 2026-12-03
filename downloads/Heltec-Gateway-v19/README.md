# Heltec Gateway V19 — poll when a transmission is missed

<!-- DOC_AUDIT_20261202_START -->
## Release status and version selection — December 2, 2026

Previous Moab gateway; signed OTA installation was verified December 2 at 7:38 PM MST. Superseded by manually installed V20. Suitable documented rollback when wired AQ sensors are not needed; retains elapsed missed-transmission polling.

[Complete firmware version index](https://github.com/canyoncountryadventure/firmware/blob/field-self-recovery-v2/README.md). Download links below were checked against GitHub file metadata; published links are pinned where the publication ref was available. Read the checksum/build manifest for the exact revision. Existing commands and deployment notes below apply to **this version**, and dated incident notes are historical. A build or published file does not establish field stability. Application updates and bootloader upgrades are separate; use the matching hardware's update method and preserve identity, keys and calibration.
<!-- DOC_AUDIT_20261202_END -->

Hardware: **Heltec WiFi LoRa 32 V4 OLED / ESP32-S3**, PlatformIO `heltec-v4`. Based on V18's Cloudflare upload firmware. V19 changes the Auto DM trigger to elapsed time since each sensor's last valid automatic reading.

## Downloads and installation status

**V19 R1 was installed on the Moab gateway by signed application-only OTA; V20 subsequently replaced it through a manual local Wi-Fi update.** The firmware compile and all gateway compatibility checks passed in [build 47017073000](https://github.com/canyoncountryadventure/firmware/actions/runs/47017073000). The links below contain the verified application BIN, companion ZIP, source commit and SHA-256.

<!-- V19_RELEASE_LINKS_START -->
[Download V19 application BIN](https://github.com/canyoncountryadventure/firmware/raw/aa910202d4471aa591d7acab89eaaaa9e8eef73f/downloads/Heltec-Gateway-v19/Heltec-Gateway-v19-12-02-26-r1.bin) · [Companion ZIP](https://github.com/canyoncountryadventure/firmware/raw/aa910202d4471aa591d7acab89eaaaa9e8eef73f/downloads/Heltec-Gateway-v19/Heltec-Gateway-v19-12-02-26-r1.zip) · [BUILD.txt (SHA-256 and exact source)](https://github.com/canyoncountryadventure/firmware/raw/aa910202d4471aa591d7acab89eaaaa9e8eef73f/downloads/Heltec-Gateway-v19/BUILD.txt) · [CI run](https://github.com/canyoncountryadventure/firmware/actions/runs/47017073000)
<!-- V19_RELEASE_LINKS_END -->

## Auto DM timing

The saved **per-station Auto DM interval** is the expected automatic reporting interval and the interval between rescue jobs while AUTO remains missing. Set it to match the field station's reporting interval. This setting does not reconfigure the field station.

| Event | Behavior |
| --- | --- |
| Valid AUTO reading at 6:17, saved interval 30 minutes | Sensor is due at 6:47. If the next AUTO reading has not arrived, queue its rescue immediately. |
| Valid AUTO resumes | Cancel pending rescue and retries for that sensor; restart its deadline from the new reading. |
| Companion sensor on the same station reports | Its own deadline resets. The missing sensor remains eligible. |
| Battery or other nonsensor telemetry arrives | Does not postpone a watched sensor's deadline. |
| No valid reply to a rescue | Keep the existing bounded attempts, then allow a new rescue job after the saved interval. |
| Gateway boots or a station is enabled/rearmed | Allow one complete saved interval before declaring a missed transmission. |
| Time synchronization or Wi-Fi unavailable | Local monotonic timers continue; captured readings wait in the upload queues. |
| Radio is handling another request | Queue overdue sensors and service them one at a time, with existing spacing and retry limits. |

There are **no top-of-hour slots, clock boundaries or additional one-hour minimum**. A 15-minute setting becomes eligible after 15 minutes; a six-hour setting after six hours. Timer rollover is covered by host tests. Timing is evaluated on gateway service passes; radio delivery and BLE acquisition remain separate from the scheduling decision.

## Commands

Send these DMs to the Heltec from an existing authorized mesh path:

```text
AUTO DM STATUS
DM STATUS MILL
AUTO DM MILL 30MIN
AUTO DM PACK 1HR
AUTO DM MATHESON 6HR
AUTO DM MILL OFF
AUTO DM OFF
POLL MILL READ
POLL PACK BOTH
SCHED STATUS
```

Auto DM intervals remain `15MIN`, `30MIN`, `45MIN`, `1HR`, `6HR`, `12HR` and `24HR`. Existing station names and node numbers remain accepted. A changed interval rearms that station and cancels its pending rescue. `POLL` remains a one-time request. The four `SCHED` slots remain independent recurring polling controls.

## Sensors and retained features

The existing 11 watches remain: Pack ultrasonic and MX2001, South Cottonwood ultrasonic, Mill Creek MX2001, Matheson MX2001, and temperature watches for Cottonwood Relay, Hidden Valley, Fishlake Hightop, Seed Relay 1, Thousand Lake Mountain and Mini Me. Existing enabled/OFF selections and saved intervals are retained. MX2501 pH still has no Auto DM rescue watch; its automatic telemetry, manual reads and explicit scheduled modes remain supported.

All seven V17/V18 polling modes, separate sensor results, targeted reply budgets, manual replies, Cloudflare uploads, TLS protections, watchdog/network recovery, signed configuration, signed application OTA and rollback remain inherited. Compatibility identity remains `HELTEC-GATEWAY-V14`; identify this release through its applied V19 OTA label and build manifest. No field-node firmware changes are required for this gateway scheduling change.

## Status receiver compatibility

V19 reports Auto DM snapshot **schema 2** with `trigger: "missed_tx"`, `clock_aligned: false` and `minimum_missing_minutes: null`. The per-watch `interval_minutes` contains the effective timeout. The accompanying remote Worker validator accepts both existing schema 1 and schema 2. That compatibility update and the dashboard's reported-policy explanation were deployed on December 2, 2026. The existing V18 gateway subsequently posted a successful heartbeat and snapshot with an empty upload queue. V19 installation was confirmed on December 2, 2026 at **7:38:02 PM MST** (December 3, 02:38:02 UTC). The authenticated gateway reported `applied=heltec-v19-r1-20261202`, phase 3, zero attempts, loader ready and a schema-2 `missed_tx` snapshot with `clock_aligned: false`. Cloudflare recorded `verified-boot` and disabled OTA in config revision 39. All 11 watch enable/interval settings and the four recurring slots matched the pre-install snapshot. A fresh Fishlake Hightop environmental upload arrived at 7:40:14 PM MST after the new boot. This confirms installation and renewed telemetry; a live missed-transmission rescue and long-duration stability still require observation.

## Build, verify and update

The V19 workflow builds `heltec-v4`, runs deadline/rollover/recovery tests and inherited gateway compatibility checks, and publishes dated application BIN/ZIP files plus `BUILD.txt`. Use the application BIN through the existing signed OTA loader. Preserve NVS, identity, PKI, Wi-Fi, channels, calibration and the bootloader; do not factory erase.

After installation, verify the applied V19 label, configuration/health HTTP success, stored schema-2 snapshot, sensor continuity and a rescue at the saved elapsed deadline. Host tests and build success verify code behavior, not physical LoRa delivery or a completed field acceptance test.

## Rollback

[Verified V18 application BIN](https://raw.githubusercontent.com/canyoncountryadventure/firmware/11b32382ef4ba482e7916efb5829e76b1d0d23eb/downloads/Heltec-Gateway-v18/Heltec-Gateway-v18-12-01-26-r1.bin) · [V18 companion ZIP](https://raw.githubusercontent.com/canyoncountryadventure/firmware/11b32382ef4ba482e7916efb5829e76b1d0d23eb/downloads/Heltec-Gateway-v18/Heltec-Gateway-v18-12-01-26-r1.zip) · [V18 checksums/source](https://raw.githubusercontent.com/canyoncountryadventure/firmware/11b32382ef4ba482e7916efb5829e76b1d0d23eb/downloads/Heltec-Gateway-v18/BUILD.txt).

V18 uses the same Cloudflare ingest endpoint but restores the previous clock-aligned Auto DM behavior. The updated Worker continues accepting V18 snapshots.
