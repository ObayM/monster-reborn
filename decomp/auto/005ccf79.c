#include "../decomp.h"

/* tests that no earlier (per the mask) bits in the word and no bits in the following words are set */
GAME_FN(0x5ccf79, CDECLCALL, uint32_t, Mantissa_IsTailZero, (uint32_t *bits, int32_t index)) {
    int32_t q = index / 32;
    int32_t r = index % 32;
    int32_t shift = (31 - r) & 31;
    uint32_t mask = ~(0xffffffffu << shift);
    uint32_t base = (uint32_t)(uintptr_t)bits;

    if ((*(uint32_t *)(uintptr_t)(base + (uint32_t)q * 4u) & mask) != 0)
        return 0;

    int32_t i = q + 1;
    if (i < 3) {
        uint32_t p = base + (uint32_t)i * 4u;
        do {
            if (*(uint32_t *)(uintptr_t)p != 0)
                return 0;
            i++;
            p += 4;
        } while (i < 3);
    }
    return 1;
}
