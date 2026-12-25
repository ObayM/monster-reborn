#include "../decomp.h"

/* returns true when a quest/condition check is not active and the gated action count is at least 5 */
GAME_FN(0x583400, CDECLCALL, uint32_t, sub_583400, (uint32_t param_1)) {
    int32_t v = (int32_t)CALL(Field_CountActiveBoth, 0x453);
    if (v > 0) {
        return 0;
    }
    uint32_t flag = ((uint8_t *)param_1)[2] & 1;
    int32_t r = (int32_t)CALL(Selection_Build, flag, 0x60d, 0);
    return r >= 5;
}
