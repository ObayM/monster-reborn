#include "../decomp.h"

/* Shifts a 96-bit value right: the bits within each word first, then whole words. */
GAME_FN(0x5cd0e6, CDECLCALL, uint32_t, Mantissa_ShiftRight, (uint32_t *value, int32_t shift)) {
    int32_t words = shift / 32;
    int32_t bits = shift % 32;
    uint32_t right = (uint32_t)bits & 31;
    uint32_t left = (uint32_t)(32 - bits) & 31;
    uint32_t mask = ~(0xffffffff << right);
    uint32_t carry = 0;
    uint32_t *word = value;

    for (int32_t i = 0; i < 3; i++) {
        uint32_t old = *word;
        uint32_t low = old & mask;
        *word = (old >> right) | carry;
        carry = low << left;
        word++;
    }

    uint32_t result = 0;
    int32_t index = 2;
    for (int32_t offset = 8; offset >= 0; offset -= 4) {
        if (index < words) {
            FIELD(uint32_t, value, offset) = 0;
            result = (uint32_t)value;
        } else {
            uint32_t moved = FIELD(uint32_t, value, (uint32_t)offset - ((uint32_t)words << 2));
            FIELD(uint32_t, value, offset) = moved;
            result = moved;
        }
        index--;
    }

    return result;
}
