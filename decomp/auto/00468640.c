#include "../types/deck_table.h"
#include "../types/side_balance.h"

/* Moves count cards between the main and side deck rows, refusing to unbalance the side deck by more than 15. */
GAME_FN(0x468640, THISCALL, uint32_t, DeckTable_ChangeSideBalance,
    (DeckTable *self, int32_t from_row, int32_t count, uint32_t *opened_dialog)) {
    CALL(DeckTable_HasRoom, self, from_row, count);

    if (self->mode != 1 || from_row == DECK_ROW_TRUNK) {
        return 0;
    }

    int32_t delta = (from_row != 0 ? 1 : -1) * count;
    SideBalance *balance = (SideBalance *)self->side_counter.obj;
    int32_t new_balance = balance->balance + delta;

    if (new_balance <= 15 && new_balance >= -15) {
        if (delta > 0) {
            CALL(SideBalance_Add, balance, count);
        } else if (delta < 0) {
            CALL(SideBalance_Subtract, balance, count);
        }
        return 1;
    }

    CALL(WindowStack_Open, DialogList_Current, 6, 400, 300);
    *opened_dialog = 1;
    return 0;
}
