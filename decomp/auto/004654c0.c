#include "../decomp.h"

/* compares the low 16 bits of Bits_Get20(*a) against those of Bits_Get20(*b) */
GAME_FN(0x4654c0, CDECLCALL, uint32_t, CompareBits20_4654c0, (uint32_t *a, uint32_t *b)) {
    uint32_t aVal = *a;
    uint32_t bVal = *b;
    uint32_t bBits = CALL(Bits_Get20, bVal) & 0xffff;
    uint32_t aBits = CALL(Bits_Get20, aVal) & 0xffff;
    return aBits - bBits;
}
