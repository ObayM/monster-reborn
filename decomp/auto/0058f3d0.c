#include "../cards.h"

/* closes the two empty places chosen for the card, for as long as it's on the table */
GAME_FN(0x58f3d0, CDECLCALL, uint16_t, Effect_58f3d0, (uint8_t *card))
{
    uint32_t i = EFFECT_AT(card) >> 1 & 0x1f;
    if (card[4] & 4 || ID(PLACE(OWNER(card), i)) != EFFECT_ID(card) || (FIELD(uint16_t, card, 4) & 0xe000) != 0x4000) return 0;
    for (uint8_t *p = card + 6; p < card + 10; p += 2)
        if (!ID(PLACE(p[0], p[1]))) CALL(Dispatch_579790, p[0], (EFFECT_AT(card) >> 1 & 0x1f) << 8 | OWNER(card), p[1] << 8 | 2);
    return 0;
}
