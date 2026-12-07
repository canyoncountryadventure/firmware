from pathlib import Path
import subprocess
root=Path(__file__).resolve().parents[2]
base="51f112a6a44127a52220dcbfce1c87fd6a2125bb"
p="src/modules/HoboHttpGatewayModule.cpp"
old=subprocess.check_output(["git","show",base+":"+p],cwd=root,text=True)
new=(root/p).read_text()
def block(s,signature):
    start=s.index(signature); first=s.index("{",start); depth=1; end=first+1
    while depth:
        depth+=(s[end]=="{")-(s[end]=="}");end+=1
    return s[start:end]
for name in ("wantPacket","isDuplicate","fillCommon","enqueueMX2001","enqueueWaterDistance","enqueueEnvironment","enqueueDevice"):
    sig="HoboHttpGatewayModule::"+name+"("
    original=block(old,sig)
    if name=="wantPacket":
        original=original.replace("HIDDEN_VALLEY_NODE","CASTLE_VALLEY1_NODE")
    assert original==block(new,sig),name
snapshot=block(new,"HoboHttpGatewayModule::autoDmSnapshotJson(")
snapshot="\n".join(line for line in snapshot.split("\n") if 'success_mask' not in line and 'requested_mask' not in line)
# V19 changes the timing contract and schema; preserve all sensor/slot fields.
def without_timing_header(value):
    return "\n".join(line for line in value.split("\n") if '\\"schema\\"' not in line and 'minimum_missing_minutes' not in line)
assert without_timing_header(snapshot)==without_timing_header(block(old,"HoboHttpGatewayModule::autoDmSnapshotJson("))
assert 'enqueueWaterQuality(mp)' in new
assert 'job.cloudOnly=true;' in new
assert 'UPLOAD_QUEUE_SIZE-8' in new
print("PASS: unchanged legacy decoders, dedupe, allowlist, auto-DM sensor/slot fields and routing")
