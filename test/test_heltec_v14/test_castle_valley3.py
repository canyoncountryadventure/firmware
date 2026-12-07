"""CV3 radio identity and targeted command contracts."""
from pathlib import Path

root = Path(__file__).resolve().parents[2]
poller = (root / "src/modules/CcaCc01DmPoller.cpp").read_text()
policy = (root / "src/modules/AutoFallbackPolicy.h").read_text()
gateway = (root / "src/modules/HoboHttpGatewayModule.cpp").read_text()
worker = (root / "cloudflare/cces-mesh-remote/worker.js").read_text()

assert 'CASTLE_VALLEY3_POLL_NODE = 647393146UL; // Seeed !26966f7a' in poller
assert 'name == "CASTLE VALLEY 3" || name == "CV3"' in poller
assert 'mode=="READ"||mode=="TEMP"||mode=="MXTEMP"?0' in poller
assert 'last == "TEMP" || last == "MXTEMP"' in poller
assert 'getFrom(&mp) != CASTLE_VALLEY3_POLL_NODE ? JobType::ENVIRONMENT : JobType::MX2001' in poller
assert '{647393146UL,  Kind::Temperature}' in policy
assert '647393146:5' in worker
assert 'from != CASTLE_VALLEY1_NODE && from != SEED_RELAY_1_NODE &&' in gateway
assert 'from == CASTLE_VALLEY1_NODE || from == SEED_RELAY_1_NODE' in gateway
assert 'getFrom(&mp)!=CASTLE_VALLEY1_POLL_NODE && getFrom(&mp)!=CASTLE_VALLEY3_POLL_NODE' in poller
assert 'if (source == CASTLE_VALLEY3_POLL_NODE) hasLevel = true;' in poller
print('PASS CV3 Seeed aliases, primary MX temperature, targeted MX2001 and MX2501')
