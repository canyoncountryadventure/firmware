# RAK Water Distance + Dual HOBO V12.1

## South Cottonwood replacement — December 7, 2026 MST

- Active station: **South Cottonwood**, former DYP 2, RAK4631/DYP-A08, `!636eb002` (1668198402). Private view only; automatic 60-minute telemetry continues via the existing DYP ingestion path in `cces-monitor`. No R14 rescue-poll or scheduled-DM support is claimed for this node.
- Retired station: **South Cottonwood (historical)**, `!65165646` (1695962694), destroyed in the flash flood. Preserve all 581 original telemetry rows and the original version 2 rating and two field points (0.85 ft → 6.6 cfs; 7.8 ft → 4,000 cfs). The old radio is blocked from new dashboard polling schedules and native ingestion is paused. Archive is private; no old observations are copied to the new node.
- Reassignment cutoff: 2026-12-08 01:52:26 UTC (December 7, 6:52:26 PM MST). Pre-cutover DYP2 bench/previous-site observations are retained in the DYP database but excluded from the new creek record. The Castle Valley Diversion station remains, with the DYP2 link removed.
- Replacement rating: `creek_stations.rating_curve` is NULL; no calibration points for 1668198402. New field points belong to this node's separate `creek_rating_measurements` record. Only explicitly valid calibrated DYP stage is converted to feet; discharge remains unavailable until a new active rating exists. Raw distance is not stage. The original rating never transfers to the replacement. The historical view defaults to 90 days to include the old record.
- Dashboard, registry, private API filters and monitoring source were updated. No radio flash, physical radio-name change, or external partner export expansion was performed. Existing archived partner-share scope is unchanged. Native watershed alert rules do not yet evaluate the separate DYP feed; no replacement notification rule was enabled.

**RAK4631 / RAK19007 · December 9, 2026.** V12.1 is the recovery revision on the V12 branch. The unified image supports MX2001, MX2501 and the existing ultrasonic sensors together or in logger-only and ultrasonic-only configurations.

- A saved `WATER OFF` boots without touching an unopened sensor UART. Runtime water toggles avoid the nRF52 core's unbounded UART shutdown. The ultrasonic receive loops process a finite batch before checking their timeout.
- HOBO recovery reconciles a missing disconnect callback against the actual central connection. A live central link is retried every two seconds, and a closed link resumes scanning or dual-logger handover. The recovery acts on the HOBO central role.
- The release verifier rejects an image that crosses the start of the RAK preferences region at `0xED000`. Use application-only updates to retain mesh identity, logger assignments, ultrasonic calibration and saved water state.

[Master release catalog](https://github.com/canyoncountryadventure/firmware/blob/field-self-recovery-v2/README.md) · [Corrected V11 recovery files](README-V11.md)

## Firmware downloads

The [RAK build and package checks](https://github.com/canyoncountryadventure/firmware/actions/runs/48439731765) passed for source `6f1f99474649011d736d5375ea4fc26a108ff964`. These application-only files were published December 9, 2026. Both contain the same verified application.

| Install method | Dated firmware |
| --- | --- |
| USB bootloader | [field-rak-water-hobo-v12-12-09-26-6f1f994-unified.uf2](https://raw.githubusercontent.com/canyoncountryadventure/firmware/a33d2e96eea644c3baae982f319bc7ea1b34d192/downloads/RAK-HOBO-v12/field-rak-water-hobo-v12-12-09-26-6f1f994-unified.uf2) |
| Nordic BLE DFU | [field-rak-water-hobo-v12-12-09-26-6f1f994-unified-OTA.zip](https://raw.githubusercontent.com/canyoncountryadventure/firmware/a33d2e96eea644c3baae982f319bc7ea1b34d192/downloads/RAK-HOBO-v12/field-rak-water-hobo-v12-12-09-26-6f1f994-unified-OTA.zip) |

[SHA-256 checksums](https://raw.githubusercontent.com/canyoncountryadventure/firmware/a33d2e96eea644c3baae982f319bc7ea1b34d192/downloads/RAK-HOBO-v12/SHA256SUMS.txt) · [Corrected V11 rollback](README-V11.md)

After flashing, `VERSION` should show **RAK WATER DISTANCE + HOBO V12.1** and source `6f1f994`. The December 6 V12 packages predate this repair.

## Ultrasonic controls

Send direct messages to the **station radio**. Commands are case-insensitive: `water off`, `Water Off` and `WATER OFF` are equivalent. The existing HOBO and recovery command matching is also case-insensitive:

| Command | Behavior |
| --- | --- |
| `WATER OFF` | Save ultrasonic disabled; stop sampling, retries, reinitialization, distance telemetry and cached distance replies. Cancel any pending distance measurement. |
| `WATER ON` | Save enabled; reinitialize the selected driver and start a fresh sampling window using retained settings. |
| `WATER SENSOR OFF` / `WATER SENSOR ON` | Aliases for the commands above. |
| `WATER STATUS` | While disabled, confirms OFF without attempting a reading. While enabled, retains the existing fresh status measurement. |
| `WATER SENSOR` | Shows Water ON/OFF, saved sensor selection and active driver without sampling. |
| `WATER CAL STATUS` | Inspect saved calibration while enabled or disabled. |
| `READ MX2001` / `READ MX2501` / `READ ALL` | Existing HOBO reads, independent of the ultrasonic setting. |

OFF survives normal reboot and application-only firmware updates. It does **not** disable HOBO Bluetooth, either logger assignment, automatic logger reporting, battery telemetry, mesh routing, watchdog or recovery. Bare `READ`, `LOGGER`, `STATUS`, `LOCK` and HOBO commands retain their existing meanings. `HOBO BLE OFF` is a separate command that disables HOBO polling, not ultrasonic sensing.

For an MX2001 + MX2501 station without ultrasonic, flash V12.1, verify `VERSION`, send `WATER OFF`, then `WATER SENSOR`. Confirm `READ MX2001`, `READ MX2501` and `LOGGER` show the intended two loggers. Confirm independent automatic logger reports after new records are written. If logger assignments already exist, retain them. Otherwise follow the V11 dual setup using the actual station logger MACs; do not copy Pack Creek addresses to another station.

## Dual HOBO quick setup

1. With HOBO BLE enabled, isolate the MX2001, verify `LOGGER`, then `LOCK` and `READ`. Wait for a connected, READY MX2001 with valid STATUS and no outstanding read.
2. Send `LOCK MX2501 AA:BB:CC:DD:EE:FF` using the secondary logger's actual MAC. Verify `LOGGER`, `AUTO STATUS`, `READ MX2001`, `READ MX2501`, `READ ALL`. Plain `READ` uses the primary in dual mode.
3. For a logger-only station, verify `WATER OFF` persisted after reboot. For an ultrasonic-only station, leave WATER ON, use `HOBO BLE OFF`, and confirm automatic distance telemetry.
4. Confirm both logger streams separately in the dashboard; an aggregate connection or temperature-only report is not proof of both readings. To replace the pH logger, use `UNLOCK MX2501` while primary active/idle before assigning its replacement.

## Power and restart behavior

OFF lowers RAK19007 IO1/P0.17, clears volatile distance/QC/flood history and lets the distance task idle at 30-second intervals. A boot with saved OFF leaves the sensor UART unopened. If sampling has already opened it, the runtime switch leaves it idle until reboot. It does not emit invalid distance packets to announce OFF. Packets queued before OFF may still finish transmitting; disabled operation does not enqueue new distance packets. It preserves selected sensor, calibration and lock, sample count, reporting schedule, adaptive/QC settings, mesh identity and both HOBO assignments. Distance measurement/configuration commands other than the inspection commands above return an OFF message until enabled. ON clears stale history and queues a fresh scheduled burst; manually forced flood mode remains part of the saved configuration.

The setting uses separate CRC-verified A/B records (`water_control_a.bin`, `water_control_b.bin`) rather than changing V11 calibration or HOBO file formats. Writes are verified before the runtime setting changes; a failed save returns an error. Repeating the current state avoids another flash write. Boot selects the newest valid record; if neither is valid or present, it defaults ON. Keep the normal application update method: a filesystem erase removes this setting along with other preferences.

For SEN0313/MB7388 with a Pololu 2810, leave its physical slide switch **OFF** for firmware power control. For a DYP-A08 wired directly to regulated 3.3 V, software OFF stops polling but cannot disconnect the sensor's supply. Disconnect it or use appropriate external switching if physical power removal is needed. Battery savings have not been measured; this release removes unnecessary ultrasonic workload when disabled, not the energy required for dual-HOBO BLE polling or LoRa.

## Install and verify

1. Confirm hardware is RAK4631/RAK19007. Save mesh settings, logger identities and calibration before updating.
2. Use the application-only UF2 through the USB bootloader, or the intact application-only OTA ZIP through the established Nordic BLE DFU procedure. Do not factory erase or flash a Scout/drone image to the station.
3. Verify `VERSION` identifies **RAK WATER DISTANCE + HOBO V12.1** and the matching source SHA. Confirm identity, channels, region, logger assignments and calibration.
4. For a station without ultrasonic, send `WATER OFF`, then `WATER SENSOR`, then both targeted HOBO reads. Verify OFF again following the next normal reboot and verify automatic logger reports.
5. For ultrasonic-equipped stations, retain ON and verify scheduled reports, calibration, `WATER READ`, adaptive/QC status and both logger reports. Exercise OFF during a measurement, then ON, on bench hardware before unattended use.

Rolling back to V11 preserves V11 calibration and logger records, but **V11 ignores the V12 OFF setting and resumes its ultrasonic work**. Installing V12.1 reads those retained control records again and can boot directly with saved OFF. The [V11 reference](README-V11.md) records the earlier physical deployment evidence.

## Retained radio and recovery controls

Meshtastic RF parameters and normal routing remain user configured. The inherited V7/V8 sensor selection, Pololu wiring and BLE controls are documented in [the full legacy reference](README-V8.md). `REBOOT` is the watchdog-origin hardware reset; `SOFT REBOOT` and `RADIO RESET` reset the CPU without deliberate identity erasure. `DFU` enters the established Nordic update procedure. `LAST RESORT` is destructive and is not part of installing or configuring V12.

## Audit and validation

The release workflow exercises the production water-control and HOBO lifecycle code with simulated hardware. Coverage includes saved OFF across reboot, repeated OFF/ON, torn settings writes, sustained UART input, missing disconnect callbacks, a rejected disconnect request, handle reuse, and dual-logger selection. A real RAK bench test is still needed for USB serial, phone BLE, directed LoRa replies, both logger reads and reports, and ultrasonic sampling after repeated resets. Battery draw with an already-open idle UART has yet to be measured.

CWR2 on V12 lost LoRa and Bluetooth after repeated HOBO recovery commands and a probable REBOOT. The affected radios did not appear in the serial monitor after a V12 retry and returned after the V11 backup was installed. The V12 saved-OFF boot defect reproduced in the host model. The selected settings and reset trace from CWR2 were unavailable, so its field trigger and the cause of the earlier Mill Creek outage remain unconfirmed.

### December 7 field-readiness and Bluetooth incident

A DYP-A08 pair temporarily stopped advertising in phone BLE apps. DYP1 subsequently produced V12 serial logs showing a watchdog reset, successful Bluetooth advertising/phone connection and another serial interruption; DYP2 returned to Meshtastic after loading V11. A crossed wire was suspected. This does not establish whether power/wiring, runtime state, or firmware caused either failure; V11 is not a proven cure. Use a known-good USB data cable, disconnect sensor/battery/solar for isolated bench checks, verify the UF2 bootloader identity, capture serial/reset diagnostics, and confirm stable application BLE plus LoRa before unattended deployment. Do not factory erase during first-line diagnosis.

The RAK platform still inherits the filesystem's automatic recovery behavior. The DYP controlled trigger still uses the framework's UART transmit path. For water-only DYP stations, `HOBO BLE OFF` disables HOBO central work while preserving phone BLE and LoRa water telemetry. For diagnostics, check `VERSION`, `WATCHDOG`, `UPTIME`, `HEALTH`, `STATS`, `DIAG`, `WATER SENSOR` and `QC STATUS`. The 12-hour preventive reboot and 90-second hardware watchdog are separate timers.
