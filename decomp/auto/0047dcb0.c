#include "../decomp.h"

/* orders two card ids by their sort rank */
GAME_FN(0x47dcb0, CDECLCALL, uint32_t, Card_CompareOrder, (const uint32_t *a, const uint32_t *b)) {
    uint32_t rank_a = CALL(Card_SortRank, *a) & 0xffff;
    uint32_t rank_b = CALL(Card_SortRank, *b) & 0xffff;
    return rank_a - rank_b;
}
