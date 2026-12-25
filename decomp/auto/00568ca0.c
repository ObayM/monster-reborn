#include "../decomp.h"

/* copies a word via a table-selected pointer, then advances the low byte of that table entry */
GAME_FN(0x568ca0, CDECLCALL, uint32_t, CopyWordAndAdvance_568ca0, (uint32_t selector, uint32_t *src)) {
    uint32_t idx = selector & 1u;
    volatile uint16_t *entry = (volatile uint16_t *)(Player_HandCount + idx * 0xd44u);
    uint32_t high = (uint32_t)(*entry >> 8);
    uint32_t *dst = (uint32_t *)(Player_Deck + idx * 0xd44u + high * 4u);

    (void)CALL(CopyWord_5675c0, dst, src);

    uint32_t v = (uint32_t)*entry;
    uint32_t newv = (((v & 0xff00u) + 0x100u) ^ (v & 0xffu)) & 0xffffu;
    *entry = (uint16_t)newv;
    return v & 0xffu;
}
