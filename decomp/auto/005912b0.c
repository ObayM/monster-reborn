#include "../decomp.h"

/* zeroes the low 16 bits of a value computed from a base and its low/high byte fields */
GAME_FN(0x5912b0, CDECLCALL, uint32_t, sub_5912b0, (uint8_t *base)) {
    if (CALL_CDECL(0x583470, base, 0, 0) == 0) {
        return 0;
    }

    uint32_t v = CALL_CDECL(0x583440, base, 0);
    uint32_t lo = v & 0xff;
    uint32_t hi = (v >> 8) & 0xff;
    uint32_t result = CALL_CDECL(0x577990, base, lo, hi);
    return result & 0xffff0000u;
}
