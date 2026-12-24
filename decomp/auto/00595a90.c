#include "../decomp.h"

/* 595ac0 for cards of kind 2 */
GAME_FN(0x595a90, CDECLCALL, uint32_t, Effect_595a90, (uint8_t *card, uint32_t a))
{
    if ((FIELD(uint16_t, card, 2) & 0x3000) != 0x2000) return 1;
    return CALL_CDECL(0x595ac0, card, a);
}
