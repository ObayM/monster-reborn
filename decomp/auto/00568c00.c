#include "../decomp.h"

/* puts a card on top of a player's deck, shifting the others down */
GAME_FN(0x568c00, CDECLCALL, uint32_t, Deck_AddOnTop, (uint32_t player, uint32_t *card)) {
    uint32_t side = player & 1;
    /* the word at Player_HandCount holds hand_count in its low byte and deck_count in its high
     * byte; one Player is 0x6a2 uint16s, and 0x351 uint32s, apart */
    uint16_t *counts = &GAME_VAR(uint16_t, ADDR(Player_HandCount)) + side * 0x6a2;
    uint32_t *deck = &Player_Deck + side * 0x351;
    uint32_t count = (uint32_t)*counts >> 8;

    if (count != 0) {
        uint32_t i = count;
        do {
            CALL(Card_Copy, (uint32_t)(deck + i), (uint32_t)(deck + i - 1));
            i--;
        } while (i != 0);
    }

    /* adding 0x100 to the word counts the deck up without touching the hand count */
    uint32_t word = *counts;
    *counts = (uint16_t)(((word & 0xff00) + 0x100) ^ (word & 0xff));

    return CALL(Card_Copy, (uint32_t)deck, (uint32_t)card);
}
