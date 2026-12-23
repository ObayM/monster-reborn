#include "../decomp.h"

/* computes ((x * 5) + 5) / 10 with signed 32-bit wraparound and truncation toward zero */
GAME_FN(0x5be050, CDECLCALL, int32_t, sub_5be050, (int32_t x)) {
    int32_t n = (int32_t)((uint32_t)x * 5u + 5u);
    return n / 10;
}
