#include "../decomp.h"

/* returns table2 base + table1[idx & 0xffff] */
GAME_FN(0x4022b0, CDECLCALL, uint32_t, sub_4022b0_4022b0, (uint32_t idx)) {
    uint32_t base = CALL_THIS(0x542220, 0x5f2578);
    uint32_t off = idx & 0xffff;
    uint32_t other = CALL_THIS(0x542220, 0x5f2548);
    return other + FIELD(uint32_t, base, off * 4);
}
