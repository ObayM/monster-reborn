#include "../types/card_tile.h"
#include "../types/deck_table.h"

/* counts the tiles of a row that are marked as picked or are the one pointed at */
GAME_FN(0x467a10, THISCALL, int32_t, DeckTable_CountPickedInRow, (DeckTable *self, int32_t row)) {
    int32_t count = 0;
    SharedRef *slot = (SharedRef *)self->rows[row].first;
    SharedRef *end = (SharedRef *)self->rows[row].last;
    while (slot != end) {
        CardTile *tile = slot->obj;
        if (tile->picked != 0 || DeckTable_PointedTile == tile) {
            count++;
        }
        slot++;
    }
    return count;
}
