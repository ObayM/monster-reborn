#include "../types/card_tile.h"
#include "../types/deck_table.h"

static int32_t RowSize(const Vector *row) {
    return row->first ? (int32_t)(row->last - row->first) >> 4 : 0;
}

/* counts the tiles of a card in a deck row. In the trunk it returns how many copies the card's tile keeps */
GAME_FN(0x4672f0, THISCALL, uint32_t, DeckTable_CountCopies, (DeckTable *self, int32_t row, int32_t card)) {
    if (row == DECK_ROW_TRUNK) {
        Vector *trunk = &self->rows[DECK_ROW_TRUNK];
        for (int32_t i = 0; i < RowSize(trunk); i++) {
            CardTile *tile = (CardTile *)((SharedRef *)trunk->first)[i].obj;
            if (tile->card == (uint32_t)card) return ((CardTile *)((SharedRef *)trunk->first)[i].obj)->copies;
        }
        return 0;
    }

    uint32_t matches = 0;
    for (int32_t i = 0; i < RowSize((Vector *)self + (row + 2)); i++) {      /* that is &self->rows[row] */
        CardTile *tile = (CardTile *)((SharedRef *)self->rows[row].first)[i].obj;
        if (tile->card == (uint32_t)card) matches++;
    }
    return matches;
}
