# RAK HOBO MX2501 Lab V1 — experimental decoding (2026-12-01)

**Research branch based on RAK-HOBO-Safe-v5. Not flashable MX2501 firmware.** No production scanner, GATT, LoRa, logger lock, gateway, or database behavior has been changed. Existing MX2001/MX2201/MX2203 support is inherited unchanged.

## Findings

Public MX2501 manufacturer data captures: [source and corresponding HOBOconnect values](https://community.openmqttgateway.com/t/feature-request-hobo-bluetooth-sensors-mx2501/4350). The observed 21-byte manufacturer data includes Onset company ID C5 00. Observed model signature: byte 2 = 0B, bytes 7–8 = 00 25. These are provisional, not a manufacturer specification.

| Field | Offset including company ID | Type |
|---|---:|---|
| Temperature raw | 12–13 | uint16 little-endian |
| Electrode raw | 14–15 | uint16 little-endian |
| pH candidate | 16–19 | IEEE-754 float32 little-endian |
| Battery raw | 20 | uint8 |

Without the company ID, subtract two from each offset. Do not apply these offsets to an entire BLE advertising PDU. Four independently decoded examples match the published app pH to 0.01 (10.15, 4.16, 8.57, 7.23). One conflicting published example decodes to 5.66 rather than the accompanying 7.72; it is preserved as a negative comparison. The status/state bytes, freshness, logging alignment, temperature transfer function, battery interpretation and calibration handling remain unverified. The empirical linear temperature and electrode-voltage formulas are estimates only. Frames with observed nonmeasurement marker or invalid values are not emitted as candidate measurements.

## Diagnostic decoder

- [Python decoder and fixtures](tools/mx2501_lab.py)
- [Download the diagnostic source](https://raw.githubusercontent.com/canyoncountryadventure/firmware/RAK-HOBO-MX2501-Lab-v1/tools/mx2501_lab.py)
- Run `python tools/mx2501_lab.py --self-test` and `python tools/mx2501_lab.py "MANUFACTURER_HEX"`.
- Output is experimental; no automatic transmissions or database writes.

## Physical validation

Use HOBOconnect to calibrate, configure Bluetooth Always On, and set a short regular logging interval. Capture manufacturer data with nRF Connect for Android near the logger, with HOBOconnect disconnected; record the matching HOBOconnect or export pH, temperature, timestamp, calibration state and logger MAC. Collect multiple temperatures and pH 4.01, 7.00 and 10.00 buffers, after equilibration. Observe at least three logging intervals, repeated advertisements, sleep/wake, calibration and electrode removal, and whether fresh advertisements continue during deployment. Compare against the actual recorded logger data, not only instantaneous app readings. Bluetooth underwater is a major constraint; verify actual geometry above water. [Manufacturer product information](https://www.onsetcomp.com/products/data-loggers/mx2501).

## Next firmware gate

Recover MX2501 model ID, channel layout, calibration and conversion from the OnsetSDK assembly (see inherited ONSETSDK.md). If advertisements cannot provide proven fresh records, extend the existing shared GATT INIT/NEWREAD64/STATUS path with validated MX2501 parsing and pointer-gated automatic reporting. If passive advertisement freshness can be proven, use an isolated, MAC-locked scanner path with duplicate suppression and fresh-record reporting; preserve existing three-model behavior. Verify the target protobuf has a dedicated pH field or define a versioned packet; verify Heltec ingestion and dashboard independently before deploying. No invented pH or temperature, no silent conversion of stale data to current observations.

## Builds and rollback

No MX2501 UF2 or OTA ZIP exists on this branch. Do not flash inherited V5 binaries expecting MX2501 support. [Existing RAK-HOBO-Safe-v5 documentation and downloads](https://github.com/canyoncountryadventure/firmware/tree/RAK-HOBO-Safe-v5) remain the rollback/reference. The eventual validated release must publish dated UF2, Nordic OTA ZIP, source commit, checksums, and complete command/installation documentation.

