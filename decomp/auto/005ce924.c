#include "../decomp.h"

/* shifts a 96-bit little-endian integer right by one bit, in place */
GAME_FN(0x5ce924, CDECLCALL, void, UInt96_Shr1, (uint32_t *p)) {
    uint32_t mid = p[1];
    uint32_t hi = p[2];

    p[1] = (mid >> 1) | (hi << 31);
    p[2] = hi >> 1;
    p[0] = (p[0] >> 1) | (mid << 31);
}
