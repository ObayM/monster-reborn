#include "../decomp.h"

/* 579930 for the card's owner unless flag 4 is set */
GAME_FN(0x5897b0, CDECLCALL, uint16_t, Effect_5897b0, (uint8_t *card))
{
    if (!(card[4] & 4)) CALL(Player_SetFlagBit_579930, card[2] & 1, 0x16, 1);
    return 0;
}
