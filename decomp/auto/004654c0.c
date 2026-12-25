#include "../decomp.h"

/* compares the low 16 bits of Card_Type(*a) against those of Card_Type(*b) */
GAME_FN(0x4654c0, CDECLCALL, uint32_t, CompareBits20_4654c0, (uint32_t *a, uint32_t *b)) {
    uint32_t aVal = *a;
    uint32_t bVal = *b;
    uint32_t bBits = CALL(Card_Type, bVal) & 0xffff;
    uint32_t aBits = CALL(Card_Type, aVal) & 0xffff;
    return aBits - bBits;
}
