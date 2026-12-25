#include "../decomp.h"

GAME_FN(0x582e60, CDECLCALL, uint32_t, CanUse_LadyAssailant, (uint8_t *card))
{
    return (GAME_VAR(uint16_t, ADDR(Player_HandCount) + (card[2] & 1) * 0xd44) & 0xff00) >= 0x300;
}
