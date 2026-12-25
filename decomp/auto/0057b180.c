#include "../decomp.h"

GAME_FN(0x57b180, CDECLCALL, uint32_t, Target_Fissure, (int param_1, uint32_t param_2)) {
    uint32_t uVar1 = (param_2 >> 8) & 0xff;
    uint32_t low = param_2 & 0xff;
    if ((int)uVar1 >= 5) {
        return 0;
    }
    if ((uint32_t)(FIELD(uint8_t, (void *)param_1, 2) & 1) == low) {
        return 0;
    }
    uint32_t bit = low & 1;
    uint32_t off = uVar1 * 0x90 + bit * 0xd44;
    if ((FIELD(uint32_t, (void *)0, ADDR(Place_Card) + off) & 0xfff) == 0) {
        return 0;
    }
    return ((uint32_t)FIELD(uint8_t, (void *)0, ADDR(Place_Flags) + off) >> 1) & 1;
}
