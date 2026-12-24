#include "../decomp.h"

/* 58b400 for cards of kind 2 */
GAME_FN(0x58b3d0, CDECLCALL, uint16_t, Effect_58b3d0, (uint8_t *card, uint32_t a))
{
    if ((FIELD(uint16_t, card, 2) & 0x3000) != 0x2000) return 0;
    return CALL_CDECL(0x58b400, card, a);
}
