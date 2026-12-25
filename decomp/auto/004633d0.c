#include "../types/deck_table.h"

/* clears the sort state of one deck row, except the trunk which gets its own reset */
GAME_FN(0x4633d0, THISCALL, void, DeckTable_ResetSort, (DeckTable *self, int32_t idx)) {
    if (idx == 3) {
        CALL(DeckTable_SortListSimple, self, 3, 1, 0, 0);
        return;
    }
    CALL(DeckTable_SortListSimple, self, idx, 7, 0, 0);
    CALL(DeckTable_SortListSimple, self, idx, 2, 0, 1);
    self->sort[idx] = 0;
}
