#include "../decomp.h"

/* zeroes three consecutive dwords at the given address */
GAME_FN(0x5cd0bf, CDECLCALL, void, Mantissa_Zero, (uint32_t *p)) {
    p[0] = 0;
    p[1] = 0;
    p[2] = 0;
}
