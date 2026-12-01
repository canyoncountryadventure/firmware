#!/usr/bin/env python3
"""Experimental MX2501 manufacturer-data decoder, not a production sensor driver."""
import argparse
import json
import math
import struct

def decode(data):
    """Accept manufacturer data with company ID C5 00, or its 19-byte value."""
    if len(data) == 19:
        data = b"\xc5\x00" + data
    if len(data) != 21 or data[:3] != b"\xc5\x00\x0b" or data[7:9] != b"\x00\x25":
        raise ValueError("not the observed MX2501 advertisement layout")
    t_raw, mv_raw, ph = struct.unpack_from("<HHf", data, 12)
    usable = data[11] == 0x32 and t_raw != 4094 and mv_raw != 0 and math.isfinite(ph) and 2 <= ph <= 12
    return {
        "model_candidate": "MX2501",
        "status_hex": data[9:12].hex(),
        "temperature_raw": t_raw,
        "electrode_raw": mv_raw,
        "battery_raw": data[20],
        "ph_candidate": ph if usable else None,
        "temperature_c_estimate": -0.02541008336 * t_raw + 77.36404759 if usable else None,
        "electrode_mv_estimate": 0.0156205128837 * mv_raw - 511.890058384 if usable else None,
        "production_validated": False,
        "note": "Experimental only; temperature/voltage estimates are empirical; freshness and calibration unverified."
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
