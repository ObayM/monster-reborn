#include "../decomp.h"

/* compares two values via Card_Defense, returning their low-16-bit difference */
GAME_FN(0x465480, CDECLCALL, uint32_t, Compare_CardDefense, (uint32_t *param_1, uint32_t *param_2)) {
    uint32_t v1 = *param_1;
    uint32_t v2 = *param_2;
    uint32_t a = CALL(Card_Defense, v2) & 0xffff;
    uint32_t b = CALL(Card_Defense, v1) & 0xffff;
    return a - b;
}
