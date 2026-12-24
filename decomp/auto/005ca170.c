#include "../decomp.h"

/* what the compiler calls for the rest of an unsigned 64-bit division */
GAME_FN(0x5ca170, STDCALL, uint64_t, aullrem_5ca170, (uint32_t a_low, uint32_t a_high, uint32_t b_low, uint32_t b_high)) {
    uint64_t a = (uint64_t)a_high << 32 | a_low, b = (uint64_t)b_high << 32 | b_low;
    return a % b;
}
