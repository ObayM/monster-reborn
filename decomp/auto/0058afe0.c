#include "../cards.h"

GAME_FN(0x58afe0, CDECLCALL, uint16_t, Run_PowerUpSelf, (uint8_t *card))
{
    if (card[4] & 4) return 0;
    CALL(Event_AddLink, OWNER(card), EFFECT_ID(card), (EFFECT_AT(card) >> 1 & 0x1f) << 8 | OWNER(card), 0xc);
    send_message(EFFECT_AT(card) << 15 | 0x94, EFFECT_AT(card) >> 1 & 0x1f, 0, 0);
    return 0;
}
