#include "../types/deck_table.h"

/* updates the totals and moves one copy between the trunk and its row */
GAME_FN(0x4648e0, THISCALL, void, DeckTable_ChangeCount, (DeckTable *self, uint32_t card, uint32_t row, int32_t amount)) {
    CALL(DeckTable_CountCard, self, card, row, amount);
    if (amount > 0) {
        CALL(DeckTable_AddToList, self, row, card, 1);
        return;
    }
    if (amount < 0) {
        CALL(DeckTable_TakeFromList, self, row, card, 1);
    }
}
