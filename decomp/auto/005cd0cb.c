#include "../decomp.h"

/* returns 1 if the three dwords at p are all zero, else 0 */
GAME_FN(0x5cd0cb, CDECLCALL, uint32_t, Mantissa_IsZero, (const uint32_t *p)) {
    for (int32_t i = 0; i < 3; ++i) {
        if (p[i] != 0) return 0;
    }
    return 1;
}
