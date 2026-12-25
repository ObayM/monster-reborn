#include "../decomp.h"

/* How many copies of one card a deck set holds, counting its main and fusion decks. */
GAME_FN(0x5bdd50, CDECLCALL, int32_t, Deck_CountCard, (uint32_t index, uint32_t value)) {
    uint32_t set = index * 0xe2u;       /* one deck set takes 0xe2 bytes */
    uint16_t card = (uint16_t)value;
    int32_t count = 0;

    uint32_t in_deck = *(uint16_t *)(ADDR(Deck_MainCount) + set);
    uint16_t *slot = (uint16_t *)(ADDR(Deck_Main) + set);
    for (uint32_t i = 0; i < in_deck; i++) {
        if (*slot++ == card) count++;
    }

    in_deck = *(uint16_t *)(ADDR(Deck_FusionCount) + set);
    slot = (uint16_t *)(ADDR(Deck_Fusion) + set);
    for (uint32_t i = 0; i < in_deck; i++) {
        if (*slot++ == card) count++;
    }

    return count;
}
