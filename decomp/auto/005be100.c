#include "../decomp.h"

GAME_FN(0x5be100, CDECLCALL, uint32_t, Save_UpdateChecksum, (void)) {
    uint16_t *p = (uint16_t *)ADDR(Save_Data);
    uint16_t sum = 0;
    int n = 0x8c2;
    GAME_VAR(uint16_t, 0xa54e42) = 0xfba5;
    do {
        sum = (uint16_t)(sum + *p);
        p++;
        n--;
    } while (n != 0);
    GAME_VAR(uint16_t, 0xa54e44) = (uint16_t)(~sum + 1);
    return (uint32_t)(uintptr_t)p;
}
