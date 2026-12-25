#include "../decomp.h"

/* compares the 16-bit values returned for the first word of two objects */
GAME_FN(0x47dcb0, CDECLCALL, uint32_t, Card_CompareOrder, (const uint32_t *a, const uint32_t *b)) {
    uint32_t va = CALL(Card_SortRank, *a) & 0xffffu;
    uint32_t vb = CALL(Card_SortRank, *b) & 0xffffu;
    return va - vb;
}
