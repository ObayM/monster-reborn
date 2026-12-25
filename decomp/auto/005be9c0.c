#include "../decomp.h"

/* Puts a card into the fusion deck while there is room and its copy limit allows it. */
GAME_FN(0x5be9c0, CDECLCALL, void, FusionDeck_AddCard, (uint32_t card)) {
    uint32_t index = card & 0xffff;

    CALL(Trunk_BeforeAdd, card);

    uint16_t entry = (&Trunk_Cards)[index];
    uint32_t limit = CALL(Card_GetLimit, card);

    if ((int32_t)(entry >> 12 & 3) < (int32_t)limit && Deck_FusionCount < 15) {
        uint16_t count = Deck_FusionCount;
        (&Deck_Fusion)[count] = (uint16_t)card;
        Deck_FusionCount = (uint16_t)(count + 1);

        uint32_t copies = ((entry & 0xf000u) + 0x1000u) ^ entry;
        (&Trunk_Cards)[index] = (uint16_t)((copies & 0x3000u) ^ entry);
    }
}
