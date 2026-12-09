#pragma once
#include <cstdint>
namespace cca_v21_commands {
// Node capability (accepted request modes) is independent of the command
// dialect understood by the installed field firmware.
inline constexpr bool targetedLevel(uint32_t node) {
    return node==1949224949UL || node==1252758033UL ||
           node==1683604927UL || node==647393146UL;
}
inline constexpr const char *primaryRead(uint32_t node, uint8_t attempt) {
    // South Cottonwood is single-MX2001; RAK V11/V12 silently ignore
    // targeted READ MX2001 when the secondary slot is not locked.
    // For dual-capable sites preserve the targeted first attempt, then
    // try the legacy command once. Only a parsed MX2001 level response
    // can satisfy the gateway's level phase.
    return targetedLevel(node) && attempt!=1 ? "READ MX2001" : "READ";
}
}
