from pathlib import Path
r=Path(__file__).resolve().parents[2]
s=(r/'src/modules/Telemetry/HOBOMX2001MX2201MX2203/HOBOMX2001MX2201MX2203Telemetry.cpp').read_text()
v=(r/'variants/nrf52840/rak4631/platformio.ini').read_text()
assert '-DDISTANCE_SENSOR_NODE=1' not in v
assert '-<modules/Telemetry/DistanceSensor/>' in v
assert 'rak4631_hobo_only_v13' in v
assert 'return sendMX2001MeasurementPacket();' in s and 'payload[2] = 2;' in s
assert 'waterHubDestination()' in s
assert 'safeLatch.set()' in s and 'safeLatch.clear()' in s
assert 'Bluefruit.setEventCallback(onStackEvent)' in s
assert 'hoboService.discover(' not in s and 'hoboCharacteristic.write(' not in s
assert 'link.owns(e)' in s and 'serviceLink(now)' in s
print('PASS: RAK V13 port source assertions')
