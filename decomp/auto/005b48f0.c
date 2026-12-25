#include "../decomp.h"

GAME_FN(0x5b48f0, CDECLCALL, uint32_t, Cpu_WantsColdWave, (uint8_t *param)) {
    uint32_t flag = (uint32_t)(param[2] & 1);
    int32_t result = (int32_t)CALL(Cpu_CompareFields, flag);
    return result > 0;
}
