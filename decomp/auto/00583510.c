#include "../cards.h"

/* Big Shield Gardna, attacked while face down, turns itself over and takes the attack; returns 0 if it did */
GAME_FN(0x583510, CDECLCALL, uint32_t, Effect_GetsPastBigShieldGardna, (uint32_t effect, uint32_t player, uint32_t place)) {
    uint32_t side = player & 1;
    uint32_t offset = side * 0xd44u + place * 0x90u;
    uint32_t card = *(uint32_t *)(ADDR(Place_Card) + offset);
    uint32_t id = card & 0xfffu;

    if (KIND(id) != KIND_BIG_SHIELD_GARDNA) return 1;
    if ((int32_t)place > 4) return 1;
    if (*(uint8_t *)(ADDR(Place_Flags) + offset) & 2) return 1;
    uint32_t word = *(uint32_t *)(ADDR(Place_Card) + offset);
    uint32_t serial = ((word >> 12) & 1) + ((word >> 24) & 0x7f) * 2;
    if (CALL(Card_IsProhibited, id, serial) != 0) return 1;

    if (!(*(uint8_t *)(ADDR(Place_Flags) + offset) & 1)) {
        CALL(Monster_SwitchPositionBy, player, place, 0, 0, id);
    }
    CALL(Place_TurnOverBy, effect, player, place, 0);
    uint32_t shown = CALL(Event_ShowEffect, player, id, place);

    uint16_t from = *(uint16_t *)(effect + 2);
    uint32_t at = ((uint32_t)(uint8_t)from >> 1) & 0x1fu;
    uint32_t what = ((shown & 0xffff0000u) | from) << 15;
    what |= 0xb1u;
    CALL(Event_Post, what, at, 1, 0);
    *(uint8_t *)(effect + 4) |= 0x0e;
    return 0;
}
