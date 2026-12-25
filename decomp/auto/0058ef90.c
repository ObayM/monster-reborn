#include "../decomp.h"

/* sends a monster away with 577a60, then a card per level or so from its owner; returns the next step, 0 when done */
GAME_FN(0x58ef90, CDECLCALL, uint16_t, Effect_58ef90, (uint8_t *card)) {
#define PLAYER (card[2] & 1)
    if (card[4] & 4) return 0;
    uint32_t state = GAME_VAR(uint16_t, Ask_RunStep);
    switch (state & 0xff) {
    case 0x80: {
        if (CALL(Effect_TargetIsThere, card, 0, 0) == 0) return 0;
        uint32_t target = CALL(Effect_GetTarget, card, 0), player = target & 0xff, place = target >> 8 & 0xff;
        if (CALL(Effect_GetsPastBigShieldGardna, card, player, place) == 0 || CALL(Place_ReturnToDeckBy, card, player, place) == 0) return 0;
        GAME_VAR(uint16_t, Ask_CostStep) &= 0xff00;
        GAME_VAR(uint16_t, Ask_RunStep) = GAME_VAR(uint8_t, Player_HandCount + PLAYER * 0xd44) << 8 | GAME_VAR(uint8_t, Ask_RunStep);
        return 0x7f;
    }
    case 0x7f: {
        uint32_t player = PLAYER;
        if (GAME_VAR(uint8_t, Player_HandCount + player * 0xd44) == 0) return 0x7e;
        if ((GAME_VAR(uint32_t, Player_Hand + player * 0xd44) >> 12 & 1) != player)
            GAME_VAR(uint16_t, Ask_CostStep) = (GAME_VAR(uint16_t, Ask_CostStep) & 0xff01) | 1;
        CALL(Hand_ToDeck, PLAYER, 0, 1);
        return 0x7f;
    }
    case 0x7e:
        CALL(Event_Post, (FIELD(uint16_t, card, 2) & 1) << 15 | 0x60, 1, 0, 0);
        if (GAME_VAR(uint8_t, Ask_CostStep) != 0) CALL(Event_Post, (PLAYER ^ 1) << 15 | 0x60, 1, 0, 0);
        return 0x7d;
    case 0x7d:
        CALL(Player_Draw, PLAYER, state >> 8);
        return 0x7c;
    }
    return 0;
}
