#include "../decomp.h"

/* modular exponentiation: (base & 0xffff) ^ (exp & 0xffff) mod (mod & 0xffff), square-and-multiply from the top set bit */
GAME_FN(0x439c00, STDCALL, uint32_t, Codec_ModPow16, (uint32_t base, uint32_t exp, uint32_t mod)) {
    uint32_t exponent = exp & 0xffff;
    if (exponent == 0) return 1;
    int32_t bit = 0x1f;
    do {
        bit--;
    } while (((exponent >> (bit & 31)) & 1) == 0);
    uint32_t result = 1;
    if (bit < 0) return exp;
    uint32_t modulus = mod & 0xffff;
    do {
        uint32_t factor = ((exponent >> (bit & 31)) & 1) ? base & 0xffff : 1;
        result = factor * result * result % modulus;
        bit--;
    } while (bit >= 0);
    return result;
}
