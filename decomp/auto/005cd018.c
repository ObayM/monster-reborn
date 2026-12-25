#include "../decomp.h"

/* bitmap helper: tests bit `index`, queries neighbors via Mantissa_IsTailZero/Mantissa_IncrementAt, then clears bits at/after it and zeroes trailing words */
GAME_FN(0x5cd018, CDECLCALL, uint32_t, Mantissa_RoundAt, (uint32_t base, int32_t index)) {
    uint32_t result = 0;
    int32_t w = index / 32;
    int32_t r = index % 32;
    int32_t sh = 31 - r;
    uint32_t *word = (uint32_t *)(base + (uint32_t)w * 4);
    uint32_t mask = (uint32_t)1 << (sh & 31);

    if ((*word & mask) != 0) {
        if (CALL(Mantissa_IsTailZero, base, (uint32_t)index + 1u) == 0) {
            result = CALL(Mantissa_IncrementAt, base, (uint32_t)index - 1u);
        }
    }
    *word = *word & ((uint32_t)0xFFFFFFFFu << (sh & 31));

    if (w + 1 < 3) {
        uint32_t cnt = (uint32_t)(3 - (w + 1));
        uint32_t *p = (uint32_t *)(base + (uint32_t)(w + 1) * 4);
        while (cnt--) {
            *p++ = 0;
        }
    }
    return result;
}
