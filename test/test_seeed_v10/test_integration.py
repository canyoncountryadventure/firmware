from pathlib import Path
s=(Path(__file__).resolve().parents[2]/"src/modules/Telemetry/HOBOMX2001MX2201MX2203/HOBOMX2001MX2201MX2203Telemetry.cpp").read_text()
for token in ["loadManaged();", "saveManaged(next)", "HOBO PAUSE ", "HOBO IGNORE ", "HOBO ENABLE ", "HOBO DISABLE ", "HOBO RESUME ", "HOBO UNIGNORE", "targetBlocked(report->peer_addr.addr)", "targetBlocked(candidateAddrRaw)", "controlState.compare_exchange_strong", "controlState.store(3)", "managedMode&&loggerType!=", "retryUntil[activeSlot]", "(!managedMode||managedAllStale) && resetMinutes", "dualManualMask==3?240000UL:120000UL"]:
    assert token in s,token
for token in ["peerMatchesCandidate(connHandle)", "link->getPeerAddr()", "setupInProgress||disconnectInProgress", "HOBO RECOVER ", "urgentOther", "dualVisitDone=false", "eligibleSlots(now)", "lastManual=now", "HOBO targeted READ cancelled by restart"]:
    assert token in s,token
assert "First LOCK and connect MX2001" not in s
assert "Dual active; UNLOCK MX2501 first" not in s
print("PASS: V10 integration contracts (source assertions, not BLE simulation)")

root=Path(__file__).resolve().parents[2]
assert 'SEEED HOBO SAFE V10' in (root/'src/modules/Telemetry/HOBOSelfRecovery/HOBOSelfRecovery.cpp').read_text()
assert '-DSEEED_HOBO_V10=1' in (root/'variants/nrf52840/seeed_xiao_nrf52840_kit/platformio.ini').read_text()
