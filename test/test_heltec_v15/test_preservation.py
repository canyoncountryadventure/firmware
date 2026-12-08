from pathlib import Path
import subprocess
root=Path(__file__).resolve().parents[2]
base="c727d1cdaac0f79b9ade7fe06e467478ec0c978b"
p="src/modules/HoboHttpGatewayModule.cpp"
old=subprocess.check_output(["git","show",base+":"+p],cwd=root,text=True)
new=(root/p).read_text()
def block(s,signature):
    start=s.index(signature); first=s.index("{",start); depth=1; end=first+1
    while depth:
        depth+=(s[end]=="{")-(s[end]=="}");end+=1
    return s[start:end]
for name in ("isDuplicate","fillCommon","enqueueMX2001","enqueueWaterDistance"):
    sig="HoboHttpGatewayModule::"+name+"("
    original=block(old,sig)
    if name=="wantPacket":
        original=original.replace("HIDDEN_VALLEY_NODE","CASTLE_VALLEY1_NODE")
    # V21 dual-sensor South Cottonwood: allow only these exact routing and
    # valid-distance watchdog changes; all other baseline bytes remain frozen.
    if name=="enqueueMX2001":
        anchor="    fillCommon(job, mp);"
        assert original.count(anchor)==1
        original=original.replace(anchor,anchor+"\n    if (job.from == 1668198402UL) job.cloudOnly = false; // MX2001 accepted by watershed ingest, not DYP-only endpoint")
    if name=="enqueueWaterDistance":
        anchor="    if (job.stageCalibrated)\n        noteAutomaticSensor"
        assert original.count(anchor)==1
        original=original.replace(anchor,"    if (job.stageCalibrated || (job.from == 1668198402UL && job.distanceValid))\n        noteAutomaticSensor")
    assert original==block(new,sig),name
snapshot=block(new,"HoboHttpGatewayModule::autoDmSnapshotJson(")
for key in ("watches","schedule_revision","configured_polls","success_mask","requested_mask","poll_protocol"):
    assert key in snapshot,key
assert 'enqueueWaterQuality(mp)' in new
assert 'job.cloudOnly=true;' in new
assert 'UPLOAD_QUEUE_SIZE-8' in new
print("PASS: legacy payload and queue preservation with V21 polling protocol")
