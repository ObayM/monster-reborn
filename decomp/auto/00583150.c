#include "../decomp.h"

/* tests whether some game selection query returns at least 2 */
GAME_FN(0x583150, CDECLCALL, uint32_t, sub_583150, (uint32_t *param_1)) {
    uint32_t v = CALL(Selection_Build, (uint32_t)(*(uint8_t *)((uint8_t *)param_1 + 2) & 1), 0x5f4, 0);
    int32_t r = (int32_t)v;
    return (uint32_t)(r >= 2);
}
