#include "../decomp.h"

/* advances a table entry's upper bit-field by 0x400000 while below 0xffc00000, keeping the low 22 bits */
GAME_FN(0x5beda0, CDECLCALL, uint32_t, Table_Advance_5beda0, (uint32_t idx)) {
    uint32_t *tbl = &GAME_VAR(uint32_t, 0xa54db8);
    uint32_t v = tbl[idx];
    uint32_t hi = v & 0xffc00000u;
    if (hi < 0xffc00000u) {
        uint32_t lo = v & 0x3fffffu;
        tbl[idx] = (hi + 0x400000u) ^ lo;
        return lo;
    }
    return v;
}
