#include "../decomp.h"

GAME_FN(0x583340, CDECLCALL, uint32_t, CanUse_DealOfPhantom, (uint32_t param_1, uint32_t param_2, int32_t param_3)) {
    int32_t iVar1;

    if (param_3 != 0) {
        return 0;
    }
    iVar1 = (int32_t)CALL(Grave_CountMonsters, FIELD(uint8_t, param_1, 2) & 1);
    return (uint32_t)(0 < iVar1);
}
