"""Reject non-application Nordic DFU/UF2 artifacts; compare actual app bytes."""
import json, struct, sys, zipfile
from pathlib import Path
uf, ota = map(Path,sys.argv[1:])
start,end=0x27000,0xED000
with zipfile.ZipFile(ota) as z:
    assert z.testzip() is None
    m=json.loads(z.read("manifest.json"))["manifest"]
    assert "application" in m and set(m)<={"application","dfu_version"},m.keys()
    a=m["application"]
    bn, dn=a["bin_file"],a["dat_file"]
    assert bn.endswith(".bin") and dn.endswith(".dat")
    assert set(z.namelist())=={"manifest.json",bn,dn},z.namelist()
    app=z.read(bn)
    assert 0<len(app)<=end-start and len(z.read(dn))>0
raw=uf.read_bytes()
assert len(raw)%512==0 and raw
blocks={}
indices=set()
count=len(raw)//512
for i in range(count):
    b=raw[512*i:512*(i+1)]
    m0,m1,flags,addr,n,index,total,family=struct.unpack_from("<8I",b)
    assert (m0,m1,struct.unpack_from("<I",b,508)[0])==(0x0A324655,0x9E5D5157,0x0AB16F30)
    assert flags==0x2000 and family==0xADA52840,(hex(flags),hex(family))
    assert 0<n<=476 and start<=addr and addr+n<=end,(hex(addr),n)
    assert total==count and 0<=index<count and index not in indices
    indices.add(index)
    for off,val in enumerate(b[32:32+n]):
        assert addr+off not in blocks
        blocks[addr+off]=val
assert min(blocks)==start
for i,v in enumerate(app):
    assert blocks.get(start+i,0xff)==v,(hex(start+i),v,blocks.get(start+i))
assert all(v in (0xff,0) for addr,v in blocks.items() if addr>=start+len(app))
print(f"PASS: app-only DFU and UF2 agree, {len(app)} app bytes, 0x{min(blocks):x}-0x{max(blocks):x}; preferences at 0x{end:x} untouched")
