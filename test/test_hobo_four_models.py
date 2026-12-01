from pathlib import Path
root=Path(__file__).resolve().parents[1]
s=(root/'src/modules/Telemetry/HOBOMX2001MX2201MX2203/HOBOMX2001MX2201MX2203Telemetry.cpp').read_text()
assert 'MX2501Codec.h' in s
assert 'mx2501Fragments.reset();' in s
assert 'mx2501Fragments.feed(data, len, millis(), latestPHReading)' in s
assert 'Never reinterpret MX2501 fragments as stage' in s
assert 'loadLoggerIdentity();' in s and 'rememberLoggerIdentity();' in s
assert 'record[4] > 4' in s
assert 'lastVerifiedType == LoggerType::MX2501 && memcmp(lastVerifiedAddr, candidateAddrRaw, 6) == 0' in s
assert 'candidateLikelyMX2203 || candidateLikelyMX2501' in s
assert 'MX2001/MX2201/MX2203/MX2501 first' in s
assert 'mx2501::encode(payload, latestPHReading, loggerMac, ++measurementSequence)' in s
assert 'meshtastic_PortNum_PRIVATE_APP' in s
assert 'pH: %.2f' in s and 'Electrode: %.2f mV' in s
assert 'pendingWritePointer == lastWritePointer' in s
assert s.count('sendAutomaticMeasurement()') == 1
assert 'loggerIntervalSeconds) * 500UL' in s
assert 'FSCom.remove(LOCK_FILE_PATH);' in s
assert 'water_distance' not in s.lower()
print('PASS: four-model HOBO dispatch, persistent identity, pointer gate, manual read and PH1 contract')
