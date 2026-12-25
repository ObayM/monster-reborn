#include "../decomp.h"

GAME_FN(0x5be950, CDECLCALL, void, SideDeck_AddCard, (uint32_t card)) {
    CALL(Trunk_BeforeAdd, card);
    if (!CALL(Deck_HasRoomForCopy, card) || Deck_SideCount >= 0xf)
        return;

    uint16_t *slot = (uint16_t *)ADDR(Trunk_Cards) + (card & 0xffff);
    uint16_t count = Deck_SideCount;
    *slot = (*slot & 0xf3ff) | ((*slot + 0x400) & 0xc00);   /* one more in the side deck count */
    ((uint16_t *)&Deck_Side)[count] = (uint16_t)card;
    Deck_SideCount = count + 1;
}
