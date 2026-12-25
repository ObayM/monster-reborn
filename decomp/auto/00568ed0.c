#include "../types/duel.h"

/* swaps the first card of this kind with one of the first limit cards */
GAME_FN(0x568ed0, CDECLCALL, void, Deck_PutNearTop, (uint32_t player, uint32_t kind, uint32_t limit)) {
    Player *self = PLAYER_OF(player);
    /* read as a word like the original does: the high byte is deck_count */
    uint16_t *counts = (uint16_t *)&self->hand_count;

    if ((*counts & 0xff00) == 0)
        return;

    uint32_t found = 0;
    for (;;) {
        uint16_t word = *(uint16_t *)&self->deck[found];
        if ((uint16_t)CALL(Card_Kind, word & 0xfff) == (uint16_t)kind)
            break;
        found++;
        if (found >= self->deck_count)
            return;
    }

    uint32_t count = (*counts >> 8) & 0xff;
    limit &= 0xffff;
    if (limit > count)
        limit = count;
    uint32_t pick = CALL(Rand_Range, limit);
    CALL(Card_Swap, &self->deck[pick], &self->deck[found]);
}
