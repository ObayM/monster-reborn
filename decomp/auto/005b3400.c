#include "../decomp.h"

GAME_FN(0x5b3400, CDECLCALL, uint32_t, Cpu_WantsToNegateSpell, (uint32_t param_1, uint16_t *param_2)) {
    if (param_2 == 0)
        return 0;
    if ((uint16_t)CALL(Card_Type, (uint32_t)*param_2) != 0x16)
        return 0;
    return CALL(Cpu_WantsToNegate, param_1, param_2);
}
