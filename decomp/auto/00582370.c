#include "../decomp.h"

GAME_FN(0x582370, CDECLCALL, uint32_t, CanUse_Gamble, (uint32_t param1, uint32_t param2, uint32_t param3)) {
    if (param3 != 0)
        return 0;

    uint32_t bit = (*(uint8_t *)(param1 + 2)) & 1u;
    uint32_t inverted = (0xffffffffu - bit) & 1u;

    if (*(uint8_t *)(ADDR(Player_HandCount) + inverted * 0xd44u) < 6u)
        return 0;

    uint32_t word = *(uint16_t *)(ADDR(Player_HandCount) + bit * 0xd44u);
    uint32_t low = word & 0xffu;
    if (low > 2u)
        return 0;

    uint32_t high = word >> 8;
    return (int32_t)high >= (int32_t)(5u - low);
}
