#include "../decomp.h"

/* 5b3fa0 if the owner's bit is set, or else 593440 */
GAME_FN(0x5952c0, CDECLCALL, uint32_t, Effect_5952c0, (uint8_t *card, uint32_t a))
{
    if ((GAME_VAR(uint8_t, 0xa54e5c) >> 1 & 3) >> (card[2] & 1) & 1) return CALL_CDECL(0x5b3fa0, card, a, 0x3f7);
    return CALL_CDECL(0x593440, card, a);
}
