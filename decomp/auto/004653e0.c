#include "../decomp.h"

/* compare two cards by their sort rank, for sorting a list */
GAME_FN(0x4653e0, CDECLCALL, int32_t, Compare_CardNumber, (uint32_t *a, uint32_t *b)) {
    uint32_t card_a = *a;
    uint16_t rank_b = (uint16_t)CALL(Card_SortRank, *b);
    return (uint16_t)CALL(Card_SortRank, card_a) - rank_b;
}
