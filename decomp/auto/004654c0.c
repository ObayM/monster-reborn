#include "../decomp.h"

/* compares the low 16 bits of Card_Type(*a) against those of Card_Type(*b) */
GAME_FN(0x4654c0, CDECLCALL, uint32_t, Compare_CardType, (uint32_t *a, uint32_t *b))
{
    uint32_t aVal = *a;
    uint32_t bVal = *b;
    uint32_t type_of_b = CALL(Card_Type, bVal) & 0xffff;
    return (CALL(Card_Type, aVal) & 0xffff) - type_of_b;
}
