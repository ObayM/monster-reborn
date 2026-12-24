#include "../decomp.h"

/* does 576960 allow this one place */
GAME_FN(0x577ac0, CDECLCALL, uint32_t, Check_577ac0, (uint32_t card, uint32_t player, uint32_t place))
{
    uint32_t bit = 1u << (player * 16 + place & 31);
    uint32_t owner = GAME_VAR(uint32_t, 0xa55d74 + (player & 1) * 0xd44 + place * 0x90) >> 12 & 1;
    return (CALL_CDECL(0x576960, card, bit, 0xd, owner == player ? 0x20000 : 0) & bit) != 0;
}
