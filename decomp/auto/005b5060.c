#include "../decomp.h"

/* checks a flag-derived condition through two helper routines */
GAME_FN(0x5b5060, CDECLCALL, uint32_t, CheckFlagCondition_5b5060, (uint8_t *param)) {
    uint32_t flag = param[2] & 1;

    if (CALL_CDECL(0x5b3d30, flag) != 0) {
        return 1;
    }

    flag = param[2] & 1;
    return (int32_t)CALL_CDECL(0x5afe90, flag) < 0;
}
