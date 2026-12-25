#include "../decomp.h"

/* does 56a000 count at least two for the opponent */
GAME_FN(0x5b4e30, CDECLCALL, uint32_t, TwoOrMore_5b4e30, (uint8_t *card))
{
    return (int32_t)CALL(CountActiveSlots_56a000, 1 - (card[2] & 1)) >= 2;
}
