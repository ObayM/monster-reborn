#include "../decomp.h"

GAME_FN(0x5be0c0, CDECLCALL, uint32_t, Save_IsValid, (void))
{
    if (Save_Magic != 0xfba5) return 0;
    uint16_t *word = (uint16_t *)ADDR(Save_Data);
    uint16_t sum = 0;
    for (uint32_t i = 0; i < 0x8c2; i++) sum += word[i];
    return Save_Checksum == (uint16_t)-sum;
}
