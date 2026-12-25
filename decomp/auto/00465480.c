#include "../decomp.h"

/* compares two cards by their defense, ascending */
GAME_FN(0x465480, CDECLCALL, uint32_t, Compare_CardDefense, (uint32_t *a, uint32_t *b)) {
    uint32_t card_a = *a;
    uint32_t card_b = *b;
    uint32_t defense_b = CALL(Card_Defense, card_b) & 0xffff;
    uint32_t defense_a = CALL(Card_Defense, card_a) & 0xffff;
    return defense_b - defense_a;
}
