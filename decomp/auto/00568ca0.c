#include "../decomp.h"

/* puts a card at the bottom of a player's deck, returns how many cards the player holds in hand */
GAME_FN(0x568ca0, CDECLCALL, uint32_t, Deck_AddAtBottom, (uint32_t player, uint32_t *card)) {
    uint32_t side = player & 1u;
    /* the hand and deck counts sit together in one word: hand in the low byte, deck in the high one */
    volatile uint16_t *counts = (volatile uint16_t *)(ADDR(Player_HandCount) + side * 0xd44u);
    uint32_t deck_count = (uint32_t)(*counts >> 8);
    uint32_t *dest = (uint32_t *)(ADDR(Player_Deck) + side * 0xd44u + deck_count * 4u);

    (void)CALL(Card_Copy, dest, card);

    uint32_t word = (uint32_t)*counts;
    uint32_t updated = (((word & 0xff00u) + 0x100u) ^ (word & 0xffu)) & 0xffffu;
    *counts = (uint16_t)updated;
    return word & 0xffu;
}
