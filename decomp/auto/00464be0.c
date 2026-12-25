#include "../types/card_tile.h"
#include "../types/deck_table.h"

/* takes a tile out of a row: counts its card down, moves the later ones up and drops the last slot */
GAME_FN(0x464be0, THISCALL, uint32_t, DeckTable_RemoveTile, (DeckTable *self, SharedRef *tile, int32_t row)) {
    uint32_t card = ((CardTile *)tile->obj)->card;
    CALL(DeckTable_ChangeCount, self, card, row, -1);

    Vector *refs = (Vector *)((uint32_t)(row + 2) * sizeof(Vector) + (uint32_t)self);    /* &self->rows[row] */
    uint32_t end = (uint32_t)refs->last;
    if ((uint32_t)tile + sizeof(SharedRef) != end) {
        SharedRef *to = tile;
        do {
            /* to[0] = to[1], as SharedRef assigns */
            SharedRef *from = to + 1;
            VCALL(to, 4);
            if (from->next) {
                to->next = from;
                to->prev = from->prev;
                from->prev->next = to;
                from->prev = to;
            }
            to->obj = from->obj;
            to++;
        } while ((uint32_t)(to + 1) != end);
    }

    uint32_t last = (uint32_t)refs->last - sizeof(SharedRef);
    VCALL(last, 0, 0);
    refs->last -= sizeof(SharedRef);
    return (uint32_t)refs->last;
}
