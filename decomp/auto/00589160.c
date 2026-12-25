#include "../cards.h"

/* the monsters Monster Reborn brought back go to the graveyard */
GAME_FN(0x589160, CDECLCALL, uint16_t, Run_CallOfTheDark, (uint8_t *card))
{
    if (card[4] & 4 || ID(PLACE(OWNER(card), EFFECT_AT(card) >> 1 & 0x1f)) != EFFECT_ID(card)) return 0;
    for (uint32_t n = 0; n < 2; n++) {
        uint32_t player = TURN_OF ^ n;
        for (uint32_t i = 0; i < 5; i++) if (CALL(Place_HasMark, player, i, 0x3f0)) CALL(Place_SendToGraveBy, card, player, i);
    }
    return 0;
}
