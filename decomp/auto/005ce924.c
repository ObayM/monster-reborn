#include "../decomp.h"

/* Shifts a 96-bit little-endian integer at *p right by one bit */
GAME_FN(0x5ce924, CDECLCALL, void, ShiftRight96_5ce924, (uint32_t *p)) {
    uint32_t old_lo = p[1];
    uint32_t old_mid = p[2];

    p[1] = (old_lo >> 1) | (old_mid << 31);
    p[2] = old_mid >> 1;
    p[0] = (p[0] >> 1) | (old_lo << 31);
}
