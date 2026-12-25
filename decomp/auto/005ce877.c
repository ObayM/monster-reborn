#include "../decomp.h"

/* adds two unsigned 32-bit values with carry detection; *out = sum, returns 1 on overflow */
GAME_FN(0x5ce877, CDECLCALL, uint32_t, UInt96_AddWord, (uint32_t a, uint32_t b, uint32_t *out)) {
    uint32_t sum = a + b;
    *out = sum;
    return sum < a || sum < b;
}
