#include "../types/deck_table.h"

/* moves the given card list into the next ring slot as an undo step, then destroys the leftover source */
GAME_FN(0x462ca0, THISCALL, uint32_t, UndoRing_Push,
        (UndoRing *self, uint32_t cards_alloc, uint32_t cards_first, uint32_t cards_last,
         uint32_t cards_cap, uint32_t from_row, uint32_t to_row)) {
    uint32_t moved[4];
    uint32_t source[6];
    uint32_t saved_from_row = from_row;
    uint32_t saved_to_row = to_row;

    int32_t current = self->current;
    int32_t next = (int32_t)((uint32_t)current + 1u) % 9;
    self->current = next;

    source[0] = cards_alloc;
    source[1] = cards_first;
    source[2] = cards_last;
    source[3] = cards_cap;
    source[4] = from_row;
    source[5] = (uint32_t)(uintptr_t)moved;

    CALL(UndoStep_MoveCards, moved, source);

    cards_first = source[1];
    cards_last = source[2];

    int32_t slot_index = self->current;
    UndoStep *slot = &self->steps[slot_index];
    CALL(UndoStep_Set, slot, moved[0], moved[1], moved[2], moved[3], saved_from_row, saved_to_row);

    int32_t newest = self->current;
    int32_t oldest = self->oldest;
    self->newest = newest;
    if (oldest == newest) {
        self->oldest = (int32_t)((uint32_t)oldest + 1u) % 9;
    }

    uint32_t entry_address = cards_first;
    if (entry_address != cards_last) {
        do {
            OwnedPtr *entry = (OwnedPtr *)(uintptr_t)entry_address;
            if (entry->owns) {
                CALL(Mem_Free, (uint32_t)(uintptr_t)entry->ptr);
            }
            entry_address += 8u;
        } while (entry_address != cards_last);
    }

    return CALL(Mem_Free, cards_first);
}
