#include "../decomp.h"

/* 577b30 for the card's place */
GAME_FN(0x57cb50, CDECLCALL, uint32_t, Effect_57cb50, (uint8_t *card))
{
    uint32_t place = FIELD(uint16_t, card, 2);
    CALL(CheckFlag_577b30, place & 1, place >> 1 & 0x1f);
    return 1;
}
