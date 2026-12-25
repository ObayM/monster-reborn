#include "../decomp.h"

/* clears the masked bit at `bit` and, while each step succeeds, bit 0 of every lower word */
GAME_FN(0x5ccfc2, CDECLCALL, uint32_t, BitArray_Clear, (uint32_t *base, int32_t bit)) {
    int32_t quot = bit / 32;
    int32_t rem = bit % 32;
    uint32_t *p = (uint32_t *)((uint8_t *)base + quot * 4);
    uint32_t mask = 1u << ((31 - rem) & 31);
    uint32_t r = CALL(AddOverflow_5ce877, *p, mask, p);
    int32_t i = quot - 1;

    if (i >= 0) {
        p = (uint32_t *)((uint8_t *)base + i * 4);
        for (;;) {
            if (r == 0) {
                return r;
            }
            r = CALL(AddOverflow_5ce877, *p, 1u, p);
            i--;
            p = (uint32_t *)((uint8_t *)p - 4);
            if (i < 0) {
                break;
            }
        }
    }
    return r;
}
