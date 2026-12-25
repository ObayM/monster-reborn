#include "../decomp.h"

/* does the owner have more than 1000 life points */
GAME_FN(0x582990, CDECLCALL, uint32_t, Check_582990, (uint8_t *card))
{
    uint32_t place = FIELD(uint16_t, card, 2);
    if ((place & 0xfc0) != 0x540) return 0;
    return GAME_VAR(uint16_t, Player_LifePoints + (place & 1) * 0xd44) > 1000;
}
