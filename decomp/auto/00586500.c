#include "../decomp.h"

GAME_FN(0x586500, CDECLCALL, uint32_t, Run_LevelUp, (uint32_t param_1, uint32_t param_2)) {
    if (((*(uint16_t *)(param_1 + 2)) & 0x3000) == 0x1000) {
        return CALL(Run_SummonNextForm, param_1, param_2);
    }
    return CALL(Run_Equip, param_1, param_2);
}
