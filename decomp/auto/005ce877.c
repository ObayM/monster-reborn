#include "../decomp.h"

/* adds two unsigned 32-bit values with carry/overflow detection; *out = sum, returns 1 on overflow */
GAME_FN(0x5ce877, CDECLCALL, uint32_t, AddOverflow_5ce877, (uint32_t a, uint32_t b, uint32_t *out)) {
    uint32_t sum = a + b;
    uint32_t carry = 0;
    if (sum < a || sum < b) {
        carry = 1;
    }
    *out = sum;
    return carry;
}
