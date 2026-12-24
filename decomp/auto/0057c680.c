#include "../decomp.h"

/* 5bcf00 for the card's owner */
GAME_FN(0x57c680, CDECLCALL, uint32_t, Effect_57c680, (uint8_t *card))
{
    CALL_CDECL(0x5bcf00, card[2] & 1, 0xffff, 2);
    return 1;
}
