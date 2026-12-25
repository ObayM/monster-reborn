#include "../decomp.h"

/* takes the card at this index out of that side's deck, the cards behind it move up.
 * The counts sit together in one word: the hand count in the low byte, the deck count
 * in the high one, so both are read and written back together. */
GAME_FN(0x569010, CDECLCALL, uint32_t, Deck_TakeAt, (uint32_t side, int32_t index, uint32_t out)) {
    uint32_t which = side & 1;
    uint16_t *counts = (uint16_t *)(ADDR(Player_HandCount) + which * 0xd44);
    uint32_t word;
    uint16_t new_counts;

    if (index >= (int32_t)(*counts >> 8)) {
        return 0;
    }
    /* 0x351 cards of 4 bytes: one player's whole block, so this is that deck's entry */
    uint32_t *card = (uint32_t *)(ADDR(Player_Deck) + (index + which * 0x351) * 4);
    CALL(Card_Copy, out, card);
    word = *counts;
    new_counts = (uint16_t)(((~word) & 0xff) ^ ((word & 0xff00) - 1));
    *counts = new_counts;
    int32_t i = index;
    if (i < (int32_t)(new_counts >> 8)) {
        do {
            CALL(Card_Copy, card, card + 1);
            i++;
            card++;
        } while (i < (int32_t)(*counts >> 8));
    }
    return 1;
}
