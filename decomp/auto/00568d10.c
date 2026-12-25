#include "../decomp.h"

/* copies a word based on the current table entry, then increments that entry's high byte */
GAME_FN(0x568d10, CDECLCALL, uint32_t, CopyWordAndIncHigh_568d10, (uint32_t param_1, uint32_t param_2)) {
    uint32_t index = param_1 & 1u;
    uint16_t *slot = (uint16_t *)(0x00a55d6au + index * 0x0d44u);
    uint32_t word = *slot;
    uint32_t dest = 0x00a566b4u + index * 0x0d44u + (word >> 8) * 4u;

    CALL(CopyWord_5675c0, dest, param_2);

    word = *slot;
    *slot = (uint16_t)(((word & 0xff00u) + 0x100u) ^ (word & 0xffu));
    return word & 0xffu;
}
