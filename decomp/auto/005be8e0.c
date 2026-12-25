#include "../decomp.h"

/* Adds a card to the main deck and counts one more copy of it in the trunk.
 * The count sits in bits 8-9 of the trunk entry, so adding 0x100 to it may
 * carry into the bits above; the expression wraps there instead. */
GAME_FN(0x5be8e0, CDECLCALL, void, Deck_AddCard, (uint32_t card)) {
    CALL(Trunk_BeforeAdd, card);
    if (CALL(Deck_HasRoomForCopy, card) != 0 && Deck_MainCount < 80) {
        uint16_t *trunk = &Trunk_Cards;
        uint16_t *deck = &Deck_Main;
        uint32_t id = card & 0xffff;
        uint32_t word = trunk[id];
        uint32_t counted = ((((word & 0xff00) + 0x100) ^ word) & 0x300) ^ word;
        uint32_t count = Deck_MainCount;

        trunk[id] = (uint16_t)counted;
        deck[count] = (uint16_t)card;
        Deck_MainCount = (uint16_t)(Deck_MainCount + 1);
    }
}
