#include "../decomp.h"

/* Screen position of one of the slot marks, x in the low half. */
GAME_FN(0x449ca0, CDECLCALL, uint64_t, FieldView_GetMarkPos, (int32_t index)) {
    uint32_t lo, hi;

    if (index < 0) {
        lo = 0x41u;
        hi = 0x48u;
    } else {
        uint32_t q = (uint32_t)index >> 1;

        if ((index & 1) != 0) {
            int32_t t = (int32_t)q - 9;
            uint32_t a = (t < 0) ? 0u : (uint32_t)t;
            uint32_t b = (q > 9u) ? 9u : q;
            lo = a * 50u + 0x41u;
            hi = b * 50u + 0x48u;
        } else {
            int32_t r = (int32_t)q + 1;
            int32_t t = r - 9;
            uint32_t a = (r > 9) ? 9u : (uint32_t)r;
            uint32_t b = (t < 0) ? 0u : (uint32_t)t;
            lo = a * 50u + 0x41u;
            hi = b * 50u + 0x48u;
        }
    }

    return ((uint64_t)hi << 32) | lo;
}
