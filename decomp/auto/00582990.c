#include "../decomp.h"

GAME_FN(0x582990, CDECLCALL, uint32_t, CanUse_RevivalJam, (uint8_t *card))
{
    uint32_t place = FIELD(uint16_t, card, 2);
    if ((place & 0xfc0) != 0x540) return 0;
    return GAME_VAR(uint16_t, ADDR(Player_LifePoints) + (place & 1) * 0xd44) > 1000;
}
