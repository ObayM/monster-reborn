#include "../decomp.h"

/* what the compiler calls to divide 64-bit numbers */
GAME_FN(0x5c5000, STDCALL, uint64_t, alldiv_5c5000, (uint32_t a_low, uint32_t a_high, uint32_t b_low, uint32_t b_high)) {
    int64_t a = (int64_t)((uint64_t)a_high << 32 | a_low), b = (int64_t)((uint64_t)b_high << 32 | b_low);
    return b == -1 ? 0 - (uint64_t)a : a / b;
}
