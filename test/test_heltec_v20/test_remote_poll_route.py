"""Exercise the actual gateway control gate with remote node DMs."""
from pathlib import Path
import re
import subprocess
import tempfile

source = (Path(__file__).resolve().parents[2] / "src/modules/HoboHttpGatewayModule.cpp").read_text()
poller = (Path(__file__).resolve().parents[2] / "src/modules/CcaCc01DmPoller.cpp").read_text()
manual = poller[poller.index('// One-time manual test remains available.'):]
assert 'last == "ALL" && target.endsWith(" READ")' in manual
assert 'mode = ConfiguredPollMode::AllHobo;' in manual
assert 'sendGatewayReply(sender, mp.channel, "One-time manual sensor read queued.' in manual
assert 'sendCc01Text(sender, "One-time manual sensor read queued.' not in manual


def method(name):
    match = re.search(r"bool " + name + r"\(.*?\)\s*\{", source, re.S)
    assert match, name
    depth = 0
    for pos in range(match.end() - 1, len(source)):
        if source[pos] == "{":
            depth += 1
        elif source[pos] == "}":
            depth -= 1
            if depth == 0:
                return source[match.start():pos + 1]
    raise AssertionError(name)


code = r'''
#include <cassert>
#include <cctype>
#include <cstdint>
#include <cstring>
struct meshtastic_MeshPacket {
    uint32_t from=1683604927, to=2740603892;
    uint8_t channel=0;
    bool pki_encrypted=false;
    struct { struct { uint8_t bytes[120]={}; size_t size=0; } payload; } decoded;
};
uint32_t getFrom(const meshtastic_MeshPacket *p) { return p->from; }
namespace cca_gateway_reboot { bool isCommand(const uint8_t *, size_t) { return false; } }
''' + method("gatewayControlPrefix") + "\n" + method("isGatewayControlDm") + r'''
int main() {
    constexpr uint32_t gateway=2740603892;
    meshtastic_MeshPacket p;
    const char *command="POLL CV3 HOBO";
    p.decoded.payload.size=std::strlen(command);
    std::memcpy(p.decoded.payload.bytes,command,p.decoded.payload.size);
    assert(isGatewayControlDm(&p,gateway)); // CV1 remote, decoded channel 0
    p.channel=1;
    assert(isGatewayControlDm(&p,gateway)); // LongFast channel 1
    p.pki_encrypted=true;
    assert(isGatewayControlDm(&p,gateway)); // PKI can decode on either channel
    p.channel=0;
    assert(isGatewayControlDm(&p,gateway));
    p.to=647393146;
    assert(!isGatewayControlDm(&p,gateway)); // direct READ to CV3 is not gateway control
    p.to=gateway; p.from=0;
    assert(!isGatewayControlDm(&p,gateway));
    p.from=gateway;
    assert(!isGatewayControlDm(&p,gateway));
    p.from=1683604927; p.channel=2;
    assert(!isGatewayControlDm(&p,gateway));
    const char *read="READ ALL";
    p.channel=0; p.decoded.payload.size=std::strlen(read);
    std::memcpy(p.decoded.payload.bytes,read,p.decoded.payload.size);
    assert(!isGatewayControlDm(&p,gateway)); // station command, not POLL
}
'''

with tempfile.TemporaryDirectory() as directory:
    path = Path(directory) / "route.cpp"
    path.write_text(code)
    binary = path.with_suffix("")
    subprocess.run(["g++", "-std=c++17", str(path), "-o", str(binary)], check=True)
    subprocess.run([str(binary)], check=True)
print("PASS remote gateway POLL route and direct-message isolation")
