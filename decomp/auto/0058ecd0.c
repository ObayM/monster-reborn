#include "../cards.h"

GAME_FN(0x58ecd0, CDECLCALL, uint16_t, Run_MaskOfRemnants, (uint8_t *card))
{
    if (card[4] & 4) return 0;
    CALL(Place_ReturnToDeckBy, card, OWNER(card), EFFECT_AT(card) >> 1 & 0x1f);
    send_message(EFFECT_AT(card) << 15 | 0x60, 1, 0, 0);
    return 0;
}
