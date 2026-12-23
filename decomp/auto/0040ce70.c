#include "../decomp.h"

/* updates fixed configuration globals from a word and duplicates a 16-bit value */
GAME_FN(0x40ce70, CDECLCALL, uint32_t, sub_40ce70, (uint32_t param_1, uint16_t *param_2)) {
    uint16_t old = GAME_VAR(uint16_t, 0xa5506a);
    uint32_t ax = ((uint32_t)old & 0xff0bu) | 0x000au;
    uint32_t ecx = param_1 & 0xffffu;
    GAME_VAR(uint32_t, 0xa5506c) = ecx;
    GAME_VAR(uint16_t, 0xa5506a) = (uint16_t)ax;

    uint8_t cl = (uint8_t)GAME_VAR(uint16_t, 0xa5506a);
    uint16_t v1 = *(volatile uint16_t *)param_2;
    uint32_t ecx2 = (uint32_t)cl & 0xfeu;
    GAME_VAR(uint16_t, 0xa55070) = v1;
    uint16_t v2 = *(volatile uint16_t *)param_2;
    GAME_VAR(uint16_t, 0xa55072) = v2;
    ecx2 |= 1u;
    GAME_VAR(uint16_t, 0xa5506a) = (uint16_t)ecx2;

    return ((uint32_t)(uintptr_t)param_2 & 0xffff0000u) | (uint32_t)v2;
}
