#include "../decomp.h"

GAME_FN(0x568ca0, CDECLCALL, uint32_t, Deck_AddAtBottom, (uint32_t selector, uint32_t *src)) {
    uint32_t idx = selector & 1u;
    volatile uint16_t *entry = (volatile uint16_t *)(ADDR(Player_HandCount) + idx * 0xd44u);
    uint32_t high = (uint32_t)(*entry >> 8);
    uint32_t *dst = (uint32_t *)(ADDR(Player_Deck) + idx * 0xd44u + high * 4u);

    (void)CALL(Card_Copy, dst, src);

    uint32_t v = (uint32_t)*entry;
    uint32_t newv = (((v & 0xff00u) + 0x100u) ^ (v & 0xffu)) & 0xffffu;
    *entry = (uint16_t)newv;
    return v & 0xffu;
}
