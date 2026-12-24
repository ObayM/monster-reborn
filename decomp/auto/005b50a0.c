#include "../decomp.h"

GAME_FN(0x5b50a0, CDECLCALL, uint32_t, sub_5b50a0, (uint8_t *param)) {
    uint32_t flag = param[2] & 1;

    if (CALL_CDECL(0x5b3d30, flag) != 0)
        return 1;

    flag = param[2] & 1;
    if ((int32_t)CALL_CDECL(0x5afe90, flag) < 0)
        return 1;

    flag = param[2] & 1;
    return ((int32_t)CALL_CDECL(0x569d50, 1 - flag) > 2) ? 1 : 0;
}
