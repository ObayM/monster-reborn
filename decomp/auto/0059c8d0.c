#include "../decomp.h"

GAME_FN(0x59c8d0, CDECLCALL, void, Standby_CastleOfDarkIllusions, (uint32_t player, uint32_t place)) {
    const uint8_t *base = (const uint8_t *)ADDR(Place_Flags);
    uint32_t idx = place * 0x90 + (player & 1) * 0xd44;
    uint16_t flags = *(const uint16_t *)(base + idx);
    if ((flags & 0x200) != 0) return;
    if ((uint8_t)(flags & 0x3c) >= 0x10) return;
    uint32_t event = ((player != 0) ? 0x8000 : 0) | 0x8b;
    if ((*(const uint8_t *)(base + (ADDR(Place_State) - ADDR(Place_Flags)) + idx) & 0x20) != 0) {
        CALL(Event_Post, event, place, 1, 0);
        return;
    }
    uint32_t card = *(const uint16_t *)(base + (ADDR(Place_Card) - ADDR(Place_Flags)) + idx) & 0xfff;
    CALL(Event_ShowEffect, player, card, place);
    CALL(Event_Post, event, place, 1, 0);
    for (uint32_t side = 0; side < 2; side++) {
        for (uint32_t i = 0; i < 5; i++) {
            const uint8_t *p = base + (side & 1) * 0xd44 + i * 0x90;
            if ((*(const uint32_t *)(p - 6) & 0xfff) == 0) continue;
            if ((*p & 2) == 0) continue;
            if ((uint16_t)CALL(Monster_Race, side, i) != 2) continue;
            if ((int32_t)CALL(Place_FindLink, side, i, player, place) < 0) continue;
            uint32_t from = ((place & 0xff) << 8) | (player & 0xff);
            uint32_t to = ((i & 0xff) << 8) | (side & 0xff);
            CALL(Event_AddLink, player, from, to, 6);
        }
    }
}
