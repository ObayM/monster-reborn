#include "../decomp.h"

GAME_FN(0x5beda0, CDECLCALL, uint32_t, Record_AddDraw, (uint32_t idx)) {
    uint32_t *tbl = &GAME_VAR(uint32_t, Record_Results);
    uint32_t v = tbl[idx];
    uint32_t hi = v & 0xffc00000u;
    if (hi < 0xffc00000u) {
        uint32_t lo = v & 0x3fffffu;
        tbl[idx] = (hi + 0x400000u) ^ lo;
        return lo;
    }
    return v;
}
