#include "../decomp.h"

/* shifts a 96-bit little-endian integer left by one bit, in place */
GAME_FN(0x5ce8f6, CDECLCALL, void, UInt96_Shl1_5ce8f6, (uint32_t *p)) {
    uint32_t lo = p[0];
    uint32_t mid = p[1];

    p[0] = lo * 2;
    p[1] = mid * 2 | (lo >> 31);
    p[2] = p[2] << 1 | (mid >> 31);
}
