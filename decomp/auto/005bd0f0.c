#include "../decomp.h"

/* Toggles bits 21..24 of global 0xa58260 based on a command ID and argument flag */
GAME_FN(0x5bd0f0, CDECLCALL, uint32_t, sub_5bd0f0, (uint32_t param_1, uint32_t param_2)) {
    uint32_t idx = param_1 - 0xf002u;
    if (idx > 0xa0u) {
        return idx;
    }

    switch (param_1) {
    case 0xf002:
    case 0xf003:
    case 0xf041:
    case 0xf042:
    case 0xf051:
    case 0xf052:
    case 0xf053:
    case 0xf054:
    case 0xf055:
    case 0xf056:
    case 0xf05a:
    case 0xf05b:
    case 0xf071:
    case 0xf073:
    case 0xf081:
    case 0xf082:
    case 0xf091:
    case 0xf092:
    case 0xf0a1:
    case 0xf0a2: {
        uint32_t g = GAME_VAR(uint32_t, 0xa58260);
        uint32_t shl = (g & 0xffe00000u) << 7;
        uint32_t sar = (shl >> 7) | ((shl & 0x80000000u) ? 0xfe000000u : 0u);
        uint32_t delta = (param_2 != 0) ? (sar + 0x200000u) : (sar - 0x200000u);
        uint32_t result = g ^ ((delta ^ g) & 0x1e00000u);
        GAME_VAR(uint32_t, 0xa58260) = result;
        return result;
    }
    default:
        return idx;
    }
}
