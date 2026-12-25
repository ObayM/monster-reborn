#include "../decomp.h"

GAME_FN(0x583400, CDECLCALL, uint32_t, CanUse_BurialFromDifferentDimension, (uint32_t param_1)) {
    int32_t v = (int32_t)CALL(Field_CountActiveBoth, 0x453);
    if (v > 0) {
        return 0;
    }
    uint32_t flag = ((uint8_t *)param_1)[2] & 1;
    int32_t r = (int32_t)CALL(Selection_Build, flag, 0x60d, 0);
    return r >= 5;
}
