#include "../decomp.h"

GAME_FN(0x5b50a0, CDECLCALL, uint32_t, sub_5b50a0, (uint8_t *param)) {
    uint32_t flag = param[2] & 1;

    if (CALL(sub_5b3d30, flag) != 0)
        return 1;

    flag = param[2] & 1;
    if ((int32_t)CALL(sub_5afe90, flag) < 0)
        return 1;

    flag = param[2] & 1;
    return ((int32_t)CALL(CountActiveSlots_569d50, 1 - flag) > 2) ? 1 : 0;
}
