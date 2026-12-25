#include "../decomp.h"

GAME_FN(0x5be0c0, CDECLCALL, uint32_t, Save_IsValid, (void))
{
    if (GAME_VAR(uint16_t, 0xa54e42) != 0xfba5) return 0;
    uint16_t sum = 0;
    for (uint32_t i = 0; i < 0x8c2; i++) sum += GAME_VAR(uint16_t, ADDR(Save_Data) + i * 2);
    return GAME_VAR(uint16_t, 0xa54e44) == (uint16_t)-sum;
}
