#include "../types/deck_table.h"
#include "../types/trunk_panel.h"

/* Sorts the trunk list by the clicked column and updates the two sort labels */
GAME_FN(0x46cab0, THISCALL, void, TrunkPanel_SortBy, (TrunkPanel *self, int32_t column, uint8_t clicked)) {
    DeckTable *current = DeckTable_Current;
    Vector *trunk = &current->rows[DECK_ROW_TRUNK];
    if (trunk->first == NULL)
        return;
    if (((trunk->last - trunk->first) & 0xfffffff0u) == 0)
        return;

    int32_t variant;
    if (clicked == 0) {
        variant = self->sort_variant;
    } else if (column == -1) {
        variant = (self->sort != -1) ? 1 : self->sort_variant % 7 + 1;
    } else if (column <= 6 || column > 8) {
        variant = (self->sort == column) ? self->sort_variant % 6 + 1 : 2;
    } else {
        variant = 1;
    }

    int32_t cell = column + 1;
    FIELD(int32_t, current, 0xfc) = column;
    switch (column) {
    case 3:
        cell = 6;
        break;
    case 7:
    case 8:
        cell = column - 3;
        break;
    case -1:
        cell = 0;
        break;
    }

    CALL(Label_SetCell, &self->sort_kind, cell);
    CALL(Label_SetCell, &self->sort_order, variant - 1);

    DeckTable *deck = (DeckTable *)(uintptr_t)self->table;
    if (column != -1) {
        CALL(DeckTable_SortListSimple, deck, DECK_ROW_TRUNK, 7, 0, 0);
        CALL(DeckTable_FilterList, deck, DECK_ROW_TRUNK, column);
        deck->sort[DECK_ROW_TRUNK] = 0;
        CALL(DeckTable_SortListSimple, deck, DECK_ROW_TRUNK, variant, 0, 0);
        CALL(DeckTable_SortListSimple, deck, DECK_ROW_TRUNK, (variant == 2) ? 6 : 2, 0, 1);
    } else {
        CALL(DeckTable_FilterList, deck, DECK_ROW_TRUNK, -1);
        if (variant == 1) {
            CALL(DeckTable_SortList, deck, DECK_ROW_TRUNK, 1, 0, -1, -1, -1, 0);
        } else {
            CALL(DeckTable_SortList, deck, DECK_ROW_TRUNK, 7, 0, -1, -1, -1, 0);
            CALL(DeckTable_SortList, deck, DECK_ROW_TRUNK, 1, 0, -2, -1, -1, 0);
            if (variant != 7)
                CALL(DeckTable_SortList, deck, DECK_ROW_TRUNK, variant, 0, 7, 0, 6, 0);
        }
    }

    self->scroll.value = 0;
    TrunkPanel_ListStale = 1;
    TrunkPanel_ScrollPending = 1;
    self->sort = column;
    self->sort_variant = variant;
    CALL(TrunkPanel_ScrollToSelection, self, 1);
}
