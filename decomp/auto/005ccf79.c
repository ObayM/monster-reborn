#include "../decomp.h"

/* tests that no earlier (per the mask) bits in the word and no bits in the following words are set */
GAME_FN(0x5ccf79, CDECLCALL, uint32_t, Mantissa_IsTailZero, (uint32_t *bits, int32_t index)) {
    int32_t word = index / 32;
    int32_t bit = index % 32;
    uint32_t mask = ~(0xffffffffu << ((31 - bit) & 31));

    if ((bits[word] & mask) != 0)
        return 0;

    for (int32_t i = word + 1; i < 3; i++) {
        if (bits[i] != 0)
            return 0;
    }
    return 1;
}
