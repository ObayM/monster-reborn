#include "../decomp.h"

/* per-player update: runs 0x575af0, resets state, then notifies 0x598590 */
GAME_FN(0x5759a0, CDECLCALL, uint32_t, sub_5759a0_5759a0, (uint32_t p1, int32_t p2, uint32_t *p3, int32_t p4)) {
    uint32_t r = (uint32_t)p2;
    if (p2 >= 0) {
        CALL_CDECL(0x575af0, p1, p3, (uint32_t)(p4 != 0));
        if (p1 == ((*p3 >> 12) & 1)) {
            CALL_CDECL(0x59ce90, p1, 1);
        }
        CALL_CDECL(0x59d240, p1);
        r = CALL_CDECL(0x598590, (uint32_t)(GAME_VAR(uint8_t, 0xa577fa) & 1), 0x1e, p1 & 0xff);
    }
    return r;
}
