#include "../decomp.h"

/* modular exponentiation: (p1 & 0xffff) ^ (uint16)p2 mod (p3 & 0xffff), square-and-multiply from the top set bit */
GAME_FN(0x439c00, STDCALL, uint32_t, ModPow16_439c00, (uint32_t base, uint32_t exp, uint32_t mod)) {
    uint32_t e = exp & 0xffff;
    int32_t bit;
    uint32_t result;
    uint32_t m;
    if (e == 0) {
        return 1;
    }
    bit = 0x1f;
    do {
        bit--;
    } while (((e >> (bit & 31)) & 1) == 0);
    result = 1;
    if (bit < 0) {
        return exp;
    }
    m = mod & 0xffff;
    do {
        uint32_t f;
        if (((e >> (bit & 31)) & 1) == 1) {
            f = base & 0xffff;
        } else {
            f = 1;
        }
        result = (f * result * result) % m;
        bit--;
    } while (bit >= 0);
    return result;
}
