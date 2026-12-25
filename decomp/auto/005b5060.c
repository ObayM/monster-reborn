#include "../decomp.h"

/* checks a flag-derived condition through two helper routines */
GAME_FN(0x5b5060, CDECLCALL, uint32_t, CheckFlagCondition_5b5060, (uint8_t *param)) {
    uint32_t flag = param[2] & 1;

    if (CALL(sub_5b3d30, flag) != 0) {
        return 1;
    }

    flag = param[2] & 1;
    return (int32_t)CALL(sub_5afe90, flag) < 0;
}
