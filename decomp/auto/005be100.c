#include "../decomp.h"

GAME_FN(0x5be100, CDECLCALL, uint32_t, Save_UpdateChecksum, (void)) {
    uint16_t *word = (uint16_t *)ADDR(Save_Data);
    uint16_t sum = 0;
    Save_Magic = 0xfba5;
    for (uint32_t i = 0; i < 0x8c2; i++) sum += word[i];
    Save_Checksum = (uint16_t)-sum;
    return (uint32_t)(uintptr_t)(word + 0x8c2);
}
