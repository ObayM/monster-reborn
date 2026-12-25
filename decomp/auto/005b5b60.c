#include "../decomp.h"

GAME_FN(0x5b5b60, CDECLCALL, uint32_t, Cpu_WantsTimeWizard, (uint8_t *param))
{
    uint32_t r = CALL(Cpu_CompareFields, (uint32_t)(param[2] & 1));
    return ((int32_t)r <= 0) ? 1 : 0;
}
