#include "../cards.h"

/* Graverobber: move the targeted card from the graveyard to the other player's hand, and mark it as played */
GAME_FN(0x58a170, CDECLCALL, uint16_t, Run_Graverobber, (uint8_t *effect)) {
    uint16_t flags = FIELD(uint16_t, effect, 4);
    if ((flags & 4) == 0 && (flags & 0xe000) == 0x4000) {
        uint32_t card = ((uint32_t)FIELD(uint16_t, effect, 8) << 16) | (uint32_t)FIELD(uint16_t, effect, 6);
        uint32_t opponent = FIELD(uint8_t, effect, 2) & 1;
        if (CALL(Grave_ToOpponentsHand, (uint32_t)effect, 1 - opponent, (uint32_t)&card) != 0) {
            uint32_t word = card;
            uint32_t serial = ((((word >> 24) & 0x7f) << 1) + ((word >> 12) & 1)) & 0xff;
            uint32_t mark = (serial << 8) | 3;
            uint32_t id = (uint32_t)FIELD(uint16_t, effect, 0);
            uint32_t player = FIELD(uint8_t, effect, 2) & 1;
            CALL(Player_AddMark, player, id, mark);
        }
    }
    return 0;
}
