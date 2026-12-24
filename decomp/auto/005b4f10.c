#include "../decomp.h"

/* checks whether a unit/state structure passes a time/turn availability test */
GAME_FN(0x5b4f10, CDECLCALL, uint32_t, sub_5b4f10_5b4f10, (uint8_t *param_1)) {
    uint32_t first, second;
    int32_t sum, diff;
    uint16_t w;
    uint32_t dl, uvar1;
    uint32_t r;

    first = CALL_CDECL(0x569c50, (uint32_t)(param_1[2] & 1), 0x4ce);
    second = CALL_CDECL(0x569c50, (uint32_t)(param_1[2] & 1), 0x15b);
    sum = (int32_t)(first + second);

    w = *(uint16_t *)(param_1 + 2);
    dl = (uint32_t)((uint8_t)w & 0x3e);
    uvar1 = (dl < 0x15) ? 1u : 0u;

    diff = sum - (int32_t)uvar1;
    if (diff > 0) {
        return 0;
    }

    r = CALL_CDECL(0x5afe90, (uint32_t)(w & 1));
    return ((int32_t)r < 0) ? 1u : 0u;
}
