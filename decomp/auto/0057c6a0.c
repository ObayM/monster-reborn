#include "../decomp.h"

/* 5bcf00 for the card's place */
GAME_FN(0x57c6a0, CDECLCALL, uint32_t, Effect_57c6a0, (uint8_t *card))
{
    uint32_t place = FIELD(uint16_t, card, 2);
    CALL(Question_Tribute, place & 1, (place >> 1 & 0x1f) << 8 | (place & 1), 1);
    return 1;
}
