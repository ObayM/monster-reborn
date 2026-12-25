#include "../decomp.h"

GAME_FN(0x5833d0, CDECLCALL, uint32_t, CanUse_FusionGate, (uint32_t param_1, uint32_t param_2, uint32_t param_3)) {
    if ((FIELD(uint16_t, param_1, 2) & 0x3000) == 0x1000)
        return CALL(CanUse_Polymerization, param_1, param_2, param_3);
    return 1;
}
