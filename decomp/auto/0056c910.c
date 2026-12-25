#include "../decomp.h"

/* Puts the named card on top of its owner's graveyard: it is swapped into the slot one past the
 * last card, then the cards above its old place are shifted down to close the gap. */
GAME_FN(0x56c910, CDECLCALL, void, Grave_BringToTop, (uint32_t player, uint32_t card)) {
    uint32_t stride = (player & 1) * 0x351;
    volatile uint8_t *count = &GAME_VAR(uint8_t, ADDR(Player_GraveCount)) + stride * 4;
    uint32_t *grave = &Player_Grave + stride;

    uint32_t count_initial = *count;
    int32_t idx = (int32_t)count_initial - 1;
    if (idx < 0)
        return;

    uint32_t wanted = card & 0xffff;
    uint32_t *scan = grave + idx;
    while ((*scan & 0xfff) != wanted) {
        idx--;
        scan--;
        if (idx < 0)
            return;
    }

    uint32_t *found = grave + idx;
    uint32_t *end = grave + count_initial;
    CALL(Card_Swap, found, end);

    int32_t j = idx;
    uint32_t count_after_swap = *count;
    uint32_t count_after_copy;
    if (j < (int32_t)count_after_swap) {
        uint32_t *cur = found;
        do {
            CALL(Card_Copy, cur, cur + 1);
            count_after_copy = *count;
            j++;
            cur++;
        } while (j < (int32_t)count_after_copy);
    }
}
