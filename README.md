# RAK Water Distance + Dual HOBO V12

**RAK4631 / RAK19007 · December 6, 2026.** Based on corrected V11 (e8ee933; audited branch head e20e3ad). V12 adds a persistent ultrasonic on/off switch. Use the same image for MX2001 + MX2501 stations with no ultrasonic, or for stations with ultrasonic installed. The default remains **ON** when no V12 control record exists, preserving existing stations' behavior.

## Firmware downloads

**Build and release verification passed:** [GitHub Actions run 47702518813](https://github.com/canyoncountryadventure/firmware/actions/runs/47702518813). Exact compiled source: `987ae781060b51a5335315c3ef9142d97f2cc57b`. Dated packages published December 6, 2026; the immutable links below select this exact build.

| Package | Verified download | Size |
| --- | --- | ---: |
| USB application-only UF2 | [field-rak-water-hobo-v12-12-06-26-987ae78-unified.uf2](https://raw.githubusercontent.com/canyoncountryadventure/firmware/a77d460b9f1ddf6f78b70374dc62a00e5b9b78db/downloads/RAK-HOBO-v12/field-rak-water-hobo-v12-12-06-26-987ae78-unified.uf2) | 1,547,776 bytes |
| Nordic BLE DFU application-only OTA ZIP | [field-rak-water-hobo-v12-12-06-26-987ae78-unified-OTA.zip](https://raw.githubusercontent.com/canyoncountryadventure/firmware/a77d460b9f1ddf6f78b70374dc62a00e5b9b78db/downloads/RAK-HOBO-v12/field-rak-water-hobo-v12-12-06-26-987ae78-unified-OTA.zip) | 774,817 bytes |
| SHA-256 manifest | [SHA256SUMS.txt](https://raw.githubusercontent.com/canyoncountryadventure/firmware/a77d460b9f1ddf6f78b70374dc62a00e5b9b78db/downloads/RAK-HOBO-v12/SHA256SUMS.txt) | 244 bytes |

- UF2 SHA-256: `e190874cd24f125a3bf3bda34715474c29b9c6276e4dd648fad1c34d0e8952da`
- OTA ZIP SHA-256: `41d96b1902d9dc9412419b5bf772d9f35b8fc264941a2ac59bbede9bd0257c4c`
- Matching application payload: 773,768 bytes; nRF52840 application range `0x26000..0xe2f00`, Nordic S140 `0x00B6`, verified init CRC16 `C98B`.
- [V12 build workflow](https://github.com/canyoncountryadventure/firmware/actions/workflows/build_rak_water_v12.yml?query=branch%3ARAK-Water-Distance-HOBO-v12)
- [Corrected V11 rollback and inherited operating reference](README-V11.md)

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

For an MX2001 + MX2501 station without ultrasonic, flash V12, verify `VERSION`, send `WATER OFF`, then `WATER SENSOR`. Confirm `READ MX2001`, `READ MX2501` and `LOGGER` show the intended two loggers. Confirm independent automatic logger reports after new records are written. If logger assignments already exist, retain them. Otherwise follow the V11 dual setup using the actual station logger MACs; do not copy Pack Creek addresses to another station.

## Power and restart behavior

OFF lowers RAK19007 IO1/P0.17, ends the reserved sensor UART, clears volatile distance/QC/flood history and lets the distance task idle at 30-second intervals. It does not emit invalid distance packets to announce OFF. Packets queued before OFF may still finish transmitting; disabled operation does not enqueue new distance packets. It preserves selected sensor, calibration and lock, sample count, reporting schedule, adaptive/QC settings, mesh identity and both HOBO assignments. Distance measurement/configuration commands other than the inspection commands above return an OFF message until enabled. ON clears stale history and queues a fresh scheduled burst; manually forced flood mode remains part of the saved configuration.

The setting uses separate CRC-verified A/B records (`water_control_a.bin`, `water_control_b.bin`) rather than changing V11 calibration or HOBO file formats. Writes are verified before the runtime setting changes; a failed save returns an error. Repeating the current state avoids another flash write. Boot selects the newest valid record; if neither is valid or present, it defaults ON. Keep the normal application update method: a filesystem erase removes this setting along with other preferences.

For SEN0313/MB7388 with a Pololu 2810, leave its physical slide switch **OFF** for firmware power control. For a DYP-A08 wired directly to regulated 3.3 V, software OFF stops polling but cannot disconnect the sensor's supply. Disconnect it or use appropriate external switching if physical power removal is needed. Battery savings have not been measured; this release removes unnecessary ultrasonic workload when disabled, not the energy required for dual-HOBO BLE polling or LoRa.

## Install and verify

1. Confirm hardware is RAK4631/RAK19007. Save mesh settings, logger identities and calibration before updating.
2. Use the application-only UF2 through the USB bootloader, or the intact application-only OTA ZIP through the established Nordic BLE DFU procedure. Do not factory erase or flash a Scout/drone image to the station.
3. Verify `VERSION` identifies **RAK WATER DISTANCE + HOBO V12** and the matching source SHA. Confirm identity, channels, region, logger assignments and calibration.
4. For a station without ultrasonic, send `WATER OFF`, then `WATER SENSOR`, then both targeted HOBO reads. Verify OFF again following the next normal reboot and verify automatic logger reports.
5. For ultrasonic-equipped stations, retain ON and verify scheduled reports, calibration, `WATER READ`, adaptive/QC status and both logger reports. Exercise OFF during a measurement, then ON, on bench hardware before unattended use.

Rolling back to V11 preserves V11 calibration and logger records, but **V11 ignores the V12 OFF setting and resumes its ultrasonic work**. Reinstalling V12 reads its retained control records again. Earlier V11 physical deployment evidence is documented in the inherited reference; it does not certify V12.

## Retained radio and recovery controls

Meshtastic RF parameters and normal routing remain user configured. The inherited V7/V8 sensor selection, Pololu wiring and BLE controls are documented in [the full legacy reference](README-V8.md). `REBOOT` is the watchdog-origin hardware reset; `SOFT REBOOT` and `RADIO RESET` reset the CPU without deliberate identity erasure. `DFU` enters the established Nordic update procedure. `LAST RESORT` is destructive and is not part of installing or configuring V12.

## Audit and validation

The V12 audit covers saved OFF at boot before driver initialization; active-job cancellation; manual and automatic sampling entry points; retry and reinitialization suppression; stale cached replies and telemetry; ON recovery; failed/torn/corrupted writes; sequence rollover; command separation from HOBO; and preservation of corrected V11 dual-slot code, ultrasonic drivers and QC algorithms.

`test/test_hobo_v12/test_water_control.py` executes production persistence, control, command routing and scheduler methods against fake storage, clock and hardware. It checks all five sampling modes and verifies the audited V11 logger/driver files remain byte-identical. Existing V5–V11 regression programs remain in the release workflow. Packaging verifies the nRF52840 family, application address range, V12/source markers, UF2 structure and matching Nordic OTA binary/init CRC, then publishes SHA-256 sums.

Physical V12 validation, actual OFF/ON power measurements and long-duration dual-logger field acceptance remain pending. No station is automatically flashed by publication.
