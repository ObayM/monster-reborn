#include "../decomp.h"

/* bitmap helper: tests bit `index`, rounds the value up through it when it was set, then clears it and the trailing words */
GAME_FN(0x5cd018, CDECLCALL, uint32_t, Mantissa_RoundAt, (uint32_t *bits, int32_t index)) {
    uint32_t result = 0;
    int32_t word_index = index / 32;
    int32_t bit = index % 32;
    int32_t shift = 31 - bit;
    uint32_t *word = &bits[word_index];
    uint32_t mask = 1u << (shift & 31);

    if ((*word & mask) != 0) {
        if (CALL(Mantissa_IsTailZero, bits, index + 1) == 0) {
            result = CALL(Mantissa_IncrementAt, bits, index - 1);
        }
    }
    *word &= 0xffffffffu << (shift & 31);

    if (word_index + 1 < 3) {
        uint32_t *rest = &bits[word_index + 1];
        for (int32_t count = 3 - (word_index + 1); count != 0; --count) {
            *rest++ = 0;
        }
    }
    return result;
}
