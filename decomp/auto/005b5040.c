#include "../decomp.h"

GAME_FN(0x5b5040, CDECLCALL, uint32_t, Cpu_WantsFusionGate, (uint8_t *param_1, uint32_t param_2)) {
    if ((*(uint8_t *)(param_1 + 3) & 0x30) != 0) {
        return 1;
    }
    return CALL(Cpu_WantsTerrain, param_1, param_2);
}
