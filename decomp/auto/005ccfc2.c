#include "../decomp.h"

/* sets the bit at `bit` and, while each step carries, bit 0 of every lower word */
GAME_FN(0x5ccfc2, CDECLCALL, uint32_t, Mantissa_IncrementAt, (uint32_t *base, int32_t bit)) {
    int32_t quot = bit / 32;
    int32_t rem = bit % 32;
    uint32_t *word = (uint32_t *)((uint8_t *)base + quot * 4);
    uint32_t mask = 1u << ((31 - rem) & 31);
    uint32_t carry = CALL(UInt96_AddWord, *word, mask, word);
    int32_t i = quot - 1;

    if (i >= 0) {
        word = (uint32_t *)((uint8_t *)base + i * 4);
        for (;;) {
            if (carry == 0) {
                return carry;
            }
            carry = CALL(UInt96_AddWord, *word, 1u, word);
            i--;
            word = (uint32_t *)((uint8_t *)word - 4);
            if (i < 0) {
                break;
            }
        }
    }
    return carry;
}
