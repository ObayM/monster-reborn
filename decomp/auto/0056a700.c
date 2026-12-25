#include "../decomp.h"

GAME_FN(0x56a700, CDECLCALL, uint32_t, Place_MoveToDeck, (uint32_t a, int32_t b)) {
    uint32_t idx = a & 1;
    uint32_t *slot = (uint32_t *)(ADDR(Place_Card) + (uint32_t)b * 0x90u + idx * 0xd44u);
    uint32_t id = *(uint16_t *)slot & 0xfffu;
    uint32_t r = CALL(Card_IsFusion, id);
    if (r == 0) {
        CALL(Deck_AddOnTop, (*slot >> 12) & 1, slot);
    } else {
        CALL(Fusion_AddCard, (*slot >> 12) & 1, slot);
    }
    CALL(Place_DropLinks, a, b);
    return CALL(Place_Clear, a, b);
}
