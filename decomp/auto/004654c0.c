#include "../decomp.h"

/* compares the low 16 bits of 0x4025d0(*a) against those of 0x4025d0(*b) */
GAME_FN(0x4654c0, CDECLCALL, uint32_t, CompareBits20_4654c0, (uint32_t *a, uint32_t *b)) {
    uint32_t aVal = *a;
    uint32_t bVal = *b;
    uint32_t bBits = CALL_CDECL(0x4025d0, bVal) & 0xffff;
    uint32_t aBits = CALL_CDECL(0x4025d0, aVal) & 0xffff;
    return aBits - bBits;
}
