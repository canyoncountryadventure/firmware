#!/usr/bin/env python3
"""Experimental MX2501 manufacturer-data decoder, not a production sensor driver."""
import argparse
import json
import math
import struct

def temperature_c(raw):
    # TempSensor3E / Sensor.TempC: SDK default 10k series resistor,
    # infinite parallel resistance. Half-count correction; log10 polynomial.
    if not 0 <= raw < 4095:
        raise ValueError("temperature ADC outside default transfer domain")
    x = raw + 0.5
    l = math.log10(10000.0 * x / (4096.0 - x))
    return 560.112 - 267.344*l + 51.576*l**2 - 5.539*l**3 + 0.24814*l**4

def electrode_mv(raw):
    # MVSensor3F.Xfer: SDK constructor constants.
    return (raw - 32768.0) * 2.048 / 4.0 / (2**15 - 1) * 1000.0

def decode(data):
    """Accept manufacturer data with company ID C5 00, or its 19-byte value."""
    if len(data) == 19:
        data = b"\xc5\x00" + data
    if len(data) != 21 or data[:3] != b"\xc5\x00\x0b" or data[7:9] != b"\x00\x25":
        raise ValueError("not the observed MX2501 advertisement layout")
    t_raw, mv_raw, ph = struct.unpack_from("<HHf", data, 12)
    usable = data[11] == 0x32 and 0 <= t_raw < 4094 and mv_raw != 0 and math.isfinite(ph) and 2 <= ph <= 12
    return {
        "model_candidate": "MX2501",
        "status_hex": data[9:12].hex(),
        "temperature_raw": t_raw,
        "electrode_raw": mv_raw,
        "battery_raw": data[20],
        "ph_candidate": ph if usable else None,
        "temperature_c_sdk_default": temperature_c(t_raw) if usable else None,
        "electrode_mv_sdk": electrode_mv(mv_raw) if usable else None,
        "production_validated": False,
        "note": "Experimental only; SDK transfer functions recovered; advertisement freshness, calibration and physical agreement unverified."
    }

def self_test():
    # Public observations: https://community.openmqttgateway.com/t/feature-request-hobo-bluetooth-sensors-mx2501/4350
    # Known mismatch retained as an explicit regression fixture, not silently discarded.
    rows = [
        ("c5000b2072560100250000329f08165387732241dc", 10.15),
        ("c5000b207256010025020032b40879a35b3d8540dc", 4.16),
        ("c5000b207256010025000032e405216741110941dc", 8.57),
        ("c5000b207256010025000032070b787a2175e740dc", 7.23),
    ]
    for h, expected in rows:
        raw = bytes.fromhex(h)
        decoded = decode(raw)
        assert round(decoded["ph_candidate"], 2) == expected
        assert decoded == decode(raw[2:])
    assert abs(temperature_c(2207) - 21.1510072684) < 1e-8
    assert abs(electrode_mv(21270) - (-179.661732841)) < 1e-8
    assert electrode_mv(32768) == 0
    mismatch = decode(bytes.fromhex("c5000b2072560100250000329f09058f003cb540dc"))
    assert round(mismatch["ph_candidate"], 2) == 5.66
    assert round(mismatch["ph_candidate"], 2) != 7.72
    assert decode(bytes.fromhex("c5000b207256010025020001fe0f017e34c0dd40da"))["ph_candidate"] is None
    raw = bytearray.fromhex(rows[0][0])
    raw[16:20] = struct.pack("<f", float("nan"))
    assert decode(bytes(raw))["ph_candidate"] is None
    raw[16:20] = struct.pack("<f", 13.0)
    assert decode(bytes(raw))["ph_candidate"] is None
    for bad in (bytes(21), bytes.fromhex(rows[0][0])[:-1]):
        try:
            decode(bad)
        except ValueError:
            pass
        else:
            raise AssertionError("accepted unrelated or truncated data")
    print("MX2501 fixture checks passed; known source mismatch reproduced.")

if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("hex", nargs="?", help="manufacturer-data hex, with or without C5 00")
    parser.add_argument("--self-test", action="store_true")
    args = parser.parse_args()
    if args.self_test:
        self_test()
    elif args.hex:
        print(json.dumps(decode(bytes.fromhex(args.hex)), indent=2, allow_nan=False))
    else:
        parser.error("provide manufacturer-data hex or --self-test")
