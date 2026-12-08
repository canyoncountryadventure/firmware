from pathlib import Path
root=Path(__file__).resolve().parents[2]
poller=(root/"src/modules/CcaCc01DmPoller.cpp").read_text()
policy=(root/"src/modules/AutoFallbackPolicy.h").read_text()
worker=(root/"cloudflare/cces-mesh-remote/worker.js").read_text()
assert 'CASTLE_VALLEY3_POLL_NODE = 647393146UL' in poller
assert 'name == "CV3"' in poller
assert '{647393146UL,  Kind::Mx2001}' in policy
assert '{647393146UL,  Kind::Mx2501}' in policy
assert '647393146:29' in worker
assert 'READ MX2001' in poller and 'READ MX2501' in poller
assert 'manual.requester=sender' in poller
print("PASS CV3 independent stage and pH, stable alias and reply route")
