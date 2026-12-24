#include "../decomp.h"

/* what the compiler calls to divide unsigned 64-bit numbers */
GAME_FN(0x5c4ed0, STDCALL, uint64_t, aulldiv_5c4ed0, (uint32_t a_low, uint32_t a_high, uint32_t b_low, uint32_t b_high)) {
    uint64_t a = (uint64_t)a_high << 32 | a_low, b = (uint64_t)b_high << 32 | b_low;
    return a / b;
}
