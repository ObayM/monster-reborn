#include "../decomp.h"

GAME_FN(0x5826d0, CDECLCALL, uint32_t, CanUse_TypeZeroMagicCrusher, (uint8_t *card, uint32_t a, uint32_t b))
{
    if (b) return 0;
    for (int32_t i = 0; i < GAME_VAR(uint8_t, ADDR(Player_HandCount) + (card[2] & 1) * 0xd44); i++) if ((uint16_t)CALL(Card_Type, GAME_VAR(uint16_t, ADDR(Player_Hand) + (card[2] & 1) * 0xd44 + i * 4) & 0xfff) == 0x16) return 2;
    return (FIELD(uint16_t, card, 2) & 0x3000) != 0x1000;
}
