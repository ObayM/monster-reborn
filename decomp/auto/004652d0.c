#include "../types/deck_table.h"

/* clears the picked card and the picked flag of every tile in the main, side and fusion rows */
GAME_FN(0x4652d0, THISCALL, void, DeckTable_ClearPicked, (DeckTable *self)) {
    DeckTable_SelectedTile = 0;
    self->held = 0;
    self->holding = 0;
    self->selected_row = -1;
    self->selected = -1;
    for (int row = DECK_ROW_MAIN; row <= DECK_ROW_FUSION; row++) {
        Vector *tiles = &self->rows[row];
        int32_t index = 0;
        for (;;) {
            SharedRef *first = (SharedRef *)tiles->first;
            int32_t count = first ? (int32_t)(tiles->last - (uint8_t *)first) >> 4 : 0;
            if (index >= count)
                break;
            SharedRef *tile = &first[index];
            index++;
            FIELD(uint32_t, tile->obj, 0x44) = 0;
        }
    }
}
