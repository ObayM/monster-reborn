#include "../decomp.h"

/* does 57f130 find anything for the card's owner */
GAME_FN(0x580d20, CDECLCALL, uint32_t, Check_580d20, (uint8_t *card, uint32_t a, uint32_t itself))
{
    return CALL_CDECL(0x57f130, card[2] & 1, 1, itself ? FIELD(uint16_t, card, 0) : 0, 0, 0) != 0;
}
