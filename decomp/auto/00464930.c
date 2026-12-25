#include "../types/card_tile.h"
#include "../types/deck_table.h"

static SharedRef *TileRefs(DeckTable *self, int32_t row) {
    return (SharedRef *)self->rows[row].first;
}

/* adds a new tile showing the card to the end of rows[*row] and returns it */
GAME_FN(0x464930, THISCALL, uint32_t, DeckTable_AddTile,
        (DeckTable *self, uint32_t card, int32_t *row, uint32_t amount)) {
    Vector *cards = &self->rows[*row];
    int32_t count = cards->first == 0 ? 0 : (int32_t)(cards->last - cards->first) >> 4;

    CardTile *tile = (CardTile *)CALL(Mem_Alloc, sizeof(CardTile));
    if (tile) {
        CALL(ScreenObject_Construct, &tile->base, 1);
        CALL(CardArt_ConstructBase, &tile->sprite);
        tile->sprite.card = 0xffffffff;     /* no picture yet */
        tile->to_x = 0;
        tile->from_x = 0;
        uint16_t face_wanted = tile->face_wanted;
        tile->to_y = 0;
        tile->from_y = 0;
        uint16_t face = tile->face;
        face_wanted = (face_wanted & 0x3fc0) | 0x8014;
        face = (face & 0x3ffe) | 0x8000;
        tile->remove = 0;
        tile->base.vtbl = ADDR(CardTile_Vtable);
        tile->x = 0;
        tile->y = 0;
        tile->scale = 0x10000;
        tile->angle = 0;
        tile->time = 0;
        tile->moving = 0;
        tile->spiral_at_turn = -1;
        tile->face_wanted = face_wanted;
        tile->face = face;
        tile->base.layer = 0;
        DeckTable_ShowPointed = 1;
        tile->turn = 0x100;                 /* face up */
        tile->unknown_1d = 0;
        tile->copies = 0;
        tile->unknown_1e = 0;
        tile->motion = TILE_GLIDE;
        tile->picked = 0;
        tile->next_card = 0;
        DeckTable_SelectedTile = 0;
        tile->card = card;
        tile->sprite.card = card;
    }

    cards = &self->rows[*row];
    SharedRef ref;
    CALL(SharedRef_ConstructTile, &ref, 0, 0);
    VCALL(&ref, 4);
    if (tile) {
        ref.obj = tile;
        ref.prev = &ref;
        ref.next = &ref;
    }
    CALL(Vector_InsertTileRef, cards, cards->last, &ref);
    CALL(SharedRef_DestructTile, &ref);

    CardTile *added = (CardTile *)TileRefs(self, *row)[count].obj;
    added->row = *row;
    CALL(DeckTable_ChangeCount, self, card, *row, amount);
    self->sort[*row] = 0;
    return (uint32_t)TileRefs(self, *row)[count].obj;
}
