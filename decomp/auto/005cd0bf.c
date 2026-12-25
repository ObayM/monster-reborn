#include "../decomp.h"

/* zeroes three consecutive dwords */
GAME_FN(0x5cd0bf, CDECLCALL, void, Mantissa_Zero, (uint32_t *p)) {
    for (int32_t i = 0; i < 3; ++i) {
        p[i] = 0;
    }
}
