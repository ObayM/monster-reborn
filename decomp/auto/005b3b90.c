#include "../decomp.h"

GAME_FN(0x5b3b90, CDECLCALL, uint32_t, Cpu_PickChain, (uint32_t param_1, uint16_t *param_2)) {
    uint32_t bits = (uint32_t)param_2[1];
    if ((((bits >> 14) & 1) ^ (bits & 1)) == param_1) {
        if (CALL(Card_IsMonster, (uint32_t)param_2[0]) == 0) {
            if ((uint16_t)CALL(Card_Kind, (uint32_t)param_2[0]) != 0x590) {
                return 0;
            }
        }
    }
    for (uint32_t entry = 0x5dd308; entry < ADDR(Cpu_PlayFirst); entry += 8) {
        if (CALL(Cpu_TryResponse, param_1, entry, param_2) != 0) {
            return 1;
        }
    }
    for (uint32_t entry = ADDR(Cpu_Responses); entry < 0x5dd308; entry += 8) {
        if (CALL(Cpu_TryResponse, param_1, entry, param_2) != 0) {
            return 1;
        }
    }
    return 0;
}
