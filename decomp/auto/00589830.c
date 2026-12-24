#include "../decomp.h"

/* rejects flagged objects or non-0x80 image state; otherwise initializes the object and returns 0x7f in AX */
GAME_FN(0x589830, CDECLCALL, uint32_t, sub_589830_589830, (uint8_t *p)) {
    uint32_t ret;

    if ((p[4] & 4) != 0) {
        return ((uint32_t)p) & 0xffff0000u;
    }
    if (GAME_VAR(uint8_t, 0xa55c8a) != 0x80) {
        return ((uint32_t)p) & 0xffff0000u;
    }
    ret = CALL_CDECL(0x576940, p, 0x7e007e0);
    return (ret & 0xffff0000u) | 0x7fu;
}
