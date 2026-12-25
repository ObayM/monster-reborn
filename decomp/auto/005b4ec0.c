#include "../decomp.h"

GAME_FN(0x5b4ec0, CDECLCALL, uint32_t, Cpu_WantsInfiniteCards, (uint32_t param_1, uint32_t param_2)) {
    uint8_t *p = (uint8_t *)param_1;
    uint8_t *table = &GAME_VAR(uint8_t, Player_HandCount);

    if (CALL(Cpu_HasNoCopyOut, param_1, param_2) != 0) {
        uint32_t idx = (uint32_t)(p[2] & 1u) * 0xd44u;
        if ((uint32_t)table[idx] > 5u) {
            return 1;
        }
    }
    return 0;
}
