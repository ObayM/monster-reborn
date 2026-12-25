#include "../decomp.h"

GAME_FN(0x56cef0, CDECLCALL, void, Hand_AddCard, (uint32_t side, uint32_t *entry)) {
    uint32_t idx = side & 1;
    uint16_t *counter = (uint16_t *)(ADDR(Player_HandCount) + idx * 0x351 * 4);
    uint32_t cnt = *(uint8_t *)counter;
    uint32_t *slot = (uint32_t *)(ADDR(Player_Hand) + (cnt + idx * 0x351) * 4);
    uint32_t v = *entry;
    uint16_t id, t;

    if ((v & 0xfff) == 0) return;
    id = (uint16_t)CALL(Card_Kind, (uint32_t)((uint16_t)v & 0xfff));
    if (id >= 0x780) {
        id = (uint16_t)CALL(Card_Kind, (uint32_t)((uint16_t)*(uint16_t *)entry & 0xfff));
        if (id <= 0x783) return;
    }
    t = (uint16_t)CALL(Card_Frame, (uint32_t)(*(uint16_t *)entry & 0xfff));
    if (t == 2) {
        CALL(Fusion_AddCard, (*entry >> 12) & 1, entry);
        return;
    }
    CALL(Card_Copy, slot, entry);
    {
        uint32_t a = *counter;
        uint32_t c = (a + 1) ^ a;
        c &= 0xff;
        *counter = (uint16_t)(c ^ a);
    }
}
