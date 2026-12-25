#include "../decomp.h"

GAME_FN(0x5b5100, CDECLCALL, uint32_t, Cpu_WantsFinalDestiny, (uint8_t *param_1)) {
    uint32_t arg = (uint32_t)(param_1[2] & 1);
    int32_t r = (int32_t)CALL(Cpu_CompareFields, arg);
    return (uint32_t)(r < 0);
}
