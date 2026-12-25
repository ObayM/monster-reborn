#include "../decomp.h"

/* is the owner's byte at a55d69 at least 3 */
GAME_FN(0x582e60, CDECLCALL, uint32_t, Check_582e60, (uint8_t *card))
{
    return (GAME_VAR(uint16_t, Player_HandCount + (card[2] & 1) * 0xd44) & 0xff00) >= 0x300;
}
