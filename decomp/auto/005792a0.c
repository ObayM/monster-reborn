#include "../types/events.h"

/* puts the picked cards, at most five, on top of the deck */
GAME_FN(0x5792a0, CDECLCALL, void, Deck_PutPickedOnTop, (uint32_t player)) {
    int32_t picked = (int32_t)CALL(Selection_GetCount);
    int32_t count;
    if (picked > 5) {
        count = 5;
    } else {
        count = (int32_t)CALL(Selection_GetCount);
    }
    int32_t last = count - 1;
    if (last < 0) {
        return;
    }
    uint32_t number = ((player != 0) ? 0x8000u : 0u) | EVENT_BRING_TO_DECK_TOP;
    int32_t entry = last + 1;
    int32_t left = entry;
    do {
        uint32_t word = *(uint32_t *)CALL(Selection_GetEntryByNumber, (uint32_t)entry);
        uint32_t high = (word >> 24) & 0x7f;
        uint32_t word2 = *(uint32_t *)CALL(Selection_GetEntryByNumber, (uint32_t)entry);
        uint32_t serial = ((word2 >> 12) & 1) + high * 2;
        CALL(Event_Post, number, PLACE_DECK, serial, 0);
        entry--;
        left--;
    } while (left != 0);
}
