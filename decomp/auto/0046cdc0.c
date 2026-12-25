#include "../types/card_tile.h"
#include "../types/deck_table.h"
#include "../types/trunk_panel.h"

/* the number of 16 byte entries between two pointers, the sign extending shift written out */
static int32_t EntryCount(uint32_t last, uint32_t first) {
    uint32_t bytes = last - first;
    if (bytes & 0x80000000)
        return (int32_t)((bytes >> 4) | 0xf0000000);
    return (int32_t)(bytes >> 4);
}

/* Looks for the selected card in the shown trunk list again when asked to, then updates the pointed card. */
GAME_FN(0x46cdc0, THISCALL, void, TrunkPanel_ScrollToSelection, (TrunkPanel *self, uint32_t search)) {
    DeckTable *table = (DeckTable *)self->table;
    Vector *tiles = &table->rows[DECK_ROW_TRUNK];
    if (tiles->first == 0 || (((uint32_t)tiles->last - (uint32_t)tiles->first) & 0xfffffff0) == 0)
        return;

    if ((uint8_t)search != 0) {
        uint32_t card = table->selected_card;
        int found = 0;
        for (int32_t i = 0; ; i++) {
            table = (DeckTable *)self->table;
            Vector *shown = &table->shown[DECK_ROW_TRUNK];
            int32_t count = 0;
            if (shown->first != 0)
                count = EntryCount((uint32_t)shown->last, (uint32_t)shown->first);
            if (i >= count)
                break;

            if (((CardEntry *)((SharedRef *)shown->first)[i].obj)->card == card) {
                table->selected = i;
                table->selected_row = DECK_ROW_TRUNK;
                found = 1;
            }
        }
        if (!found) {
            table = (DeckTable *)self->table;
            table->selected_row = -1;
            table->selected = -1;
        }
    }

    if (DeckTable_PointedTile != 0) {
        if (((CardTile *)DeckTable_PointedTile)->row == DECK_ROW_TRUNK)
            CALL(TrunkPanel_UpdatePointedCard, self);
        return;
    }
    if (((DeckTable *)self->table)->selected != -1)
        CALL(TrunkPanel_UpdatePointedCard, self);
}
