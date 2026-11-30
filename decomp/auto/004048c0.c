#include "../decomp.h"

/* increments a counter, updates flag bits, calls sub_4811f0, then clears bit 14 of a global flag word */
GAME_FN(0x4048c0, CDECLCALL, uint32_t, sub_4048c0, (void)) {
    uint32_t t = GAME_VAR(uint32_t, 0xa550a0) & 0xffff;
    uint16_t w = GAME_VAR(uint16_t, 0xa577fa);
    w = (uint16_t)(w ^ 1);
    w = (uint16_t)(w | 0xe);
    GAME_VAR(uint16_t, 0xa577f8) = (uint16_t)(GAME_VAR(uint16_t, 0xa577f8) + 1);
    GAME_VAR(uint16_t, 0xa577fe) = 0;
    GAME_VAR(uint16_t, 0xa577fa) = w;
    CALL_CDECL(0x4811f0, 1 - (t >> 15), 0xffffffff);
    uint32_t v = GAME_VAR(uint32_t, 0xa558ac);
    v &= 0xffffbfff;
    GAME_VAR(uint32_t, 0xa558ac) = v;
    return v;
}
