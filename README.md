# RAK HOBO MX2501 Lab V1 — experimental decoding (2026-12-01)

<!-- DOC_AUDIT_20261202_START -->
## Release status and version selection — December 2, 2026

Experimental MX2501 decoding lab branch. Do not select it as a deployed field release merely because it has a versioned branch.

[Complete firmware version index](https://github.com/canyoncountryadventure/firmware/blob/field-self-recovery-v2/README.md). Download links below were checked against GitHub file metadata; published links are pinned where the publication ref was available. Read the checksum/build manifest for the exact revision. Existing commands and deployment notes below apply to **this version**, and dated incident notes are historical. A build or published file does not establish field stability. Application updates and bootloader upgrades are separate; use the matching hardware's update method and preserve identity, keys and calibration.
<!-- DOC_AUDIT_20261202_END -->

**Research branch based on RAK-HOBO-Safe-v5. Not flashable MX2501 firmware.** No production scanner, GATT, LoRa, logger lock, gateway, or database behavior has been changed. Existing MX2001/MX2201/MX2203 support is inherited unchanged.

## Findings

Public MX2501 manufacturer data captures: [source and corresponding HOBOconnect values](https://community.openmqttgateway.com/t/feature-request-hobo-bluetooth-sensors-mx2501/4350). The observed 21-byte manufacturer data includes Onset company ID C5 00. Observed model signature: byte 2 = 0B, bytes 7–8 = 00 25. These are provisional, not a manufacturer specification.

| Field | Offset including company ID | Type |
|---|---:|---|
| Temperature raw | 12–13 | uint16 little-endian |
| Electrode raw | 14–15 | uint16 little-endian |
| pH candidate | 16–19 | IEEE-754 float32 little-endian |
| Battery raw | 20 | uint8 |

Without the company ID, subtract two from each offset. Do not apply these offsets to an entire BLE advertising PDU. Four independently decoded examples match the published app pH to 0.01 (10.15, 4.16, 8.57, 7.23). One conflicting published example decodes to 5.66 rather than the accompanying 7.72; it is preserved as a negative comparison. The status/state bytes, freshness, logging alignment, application of calibration coefficients and battery interpretation remain unverified. The default temperature and voltage transfer functions are now recovered directly from OnsetSDK; see the SDK record below. Physical agreement is not yet established. Frames with observed nonmeasurement marker or invalid values are not emitted as candidate measurements.

## Diagnostic decoder

- [Python decoder and fixtures](tools/mx2501_lab.py)
- [Download the diagnostic source](https://raw.githubusercontent.com/canyoncountryadventure/firmware/RAK-HOBO-MX2501-Lab-v1/tools/mx2501_lab.py)
- Run `python tools/mx2501_lab.py --self-test` and `python tools/mx2501_lab.py "MANUFACTURER_HEX"`.
- Output is experimental; no automatic transmissions or database writes.

## Physical validation

Use HOBOconnect to calibrate, configure Bluetooth Always On, and set a short regular logging interval. Capture manufacturer data with nRF Connect for Android near the logger, with HOBOconnect disconnected; record the matching HOBOconnect or export pH, temperature, timestamp, calibration state and logger MAC. Collect multiple temperatures and pH 4.01, 7.00 and 10.00 buffers, after equilibration. Observe at least three logging intervals, repeated advertisements, sleep/wake, calibration and electrode removal, and whether fresh advertisements continue during deployment. Compare against the actual recorded logger data, not only instantaneous app readings. Bluetooth underwater is a major constraint; verify actual geometry above water. [Manufacturer product information](https://www.onsetcomp.com/products/data-loggers/mx2501).

## SDK extraction — December 1, 2026

Extracted OnsetSDK.dll (2,793,472 bytes) from the Android arm64 APK assembly store, SHA-256 `61d23750eab672963cd717faf52fdfb089fb5c4a566bd821bff90046cc040d94`. Parsed PE/CLI metadata and method IL directly. No proprietary assembly is committed.

- MX2501 PID 9472 (0x2500), firmware type RADIO_SECURE; raw data source NEWREAD64; NEWREAD map 1,2,3,4. This establishes SDK intent, not a captured GATT response or authentication compatibility.
- Channel 1 TempSensor3E, channel 2 MVSensor3F, channel 3 derived pHSensor40 (depends on 1 and 2), channel 4 BatteryType2501.
- TempSensor3E.Xfer (0x060006D9) calls Sensor.TempC (0x0600057E). Default 12-bit ADC, 10k series resistance, infinite parallel resistance: x=raw+0.5; L=log10(10000*x/(4096-x)); T_C=560.112-267.344*L+51.576*L^2-5.539*L^3+0.24814*L^4, before SDK rounding. Alternate resistor settings exist; defaults are not proof of physical logger parameters.
- MVSensor3F.Xfer (0x060005CC): mV=(raw-32768)*2.048/4/(2^15-1)*1000. 16-bit ADC with gain 4.
- pHSensor40.Xfer (0x060005DA) converts integer bits to bytes and calls BitConverter.ToSingle. This supports the direct float interpretation of the public BLE capture. A separate derived pH method uses temperature and electrode voltage with temperature-dependent Nernst scaling; calibration records include slope, offset, date and buffer data. Do not substitute uncalibrated derived pH for the logger float.
- Example public packet raw 2207 and 21270 yields 21.151 C and -179.662 mV under the recovered default transfers. pH bits give 10.1532049. All remain pending physical comparison.

## Next firmware gate

Capture actual MX2501 advertisement and GATT packets and confirm physical temperature, voltage, pH, calibration and fresh-record semantics. If advertisements cannot provide proven fresh records, extend the existing shared GATT INIT/NEWREAD64/STATUS path with validated MX2501 parsing and pointer-gated automatic reporting. If passive advertisement freshness can be proven, use an isolated, MAC-locked scanner path with duplicate suppression and fresh-record reporting; preserve existing three-model behavior. Verify the target protobuf has a dedicated pH field or define a versioned packet; verify Heltec ingestion and dashboard independently before deploying. No invented pH or temperature, no silent conversion of stale data to current observations.

## Builds and rollback

No MX2501 UF2 or OTA ZIP exists on this branch. Do not flash inherited V5 binaries expecting MX2501 support. [Existing RAK-HOBO-Safe-v5 documentation and downloads](https://github.com/canyoncountryadventure/firmware/tree/RAK-HOBO-Safe-v5) remain the rollback/reference. The eventual validated release must publish dated UF2, Nordic OTA ZIP, source commit, checksums, and complete command/installation documentation.

