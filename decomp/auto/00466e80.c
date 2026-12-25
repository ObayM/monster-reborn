#include "../types/deck_table.h"

/* moves a card tile into another row, keeping the trunk count up to date */
GAME_FN(0x466e80, THISCALL, void, DeckTable_MoveTile,
    (DeckTable *self, int32_t from_row, SharedRef *tile_ref, int32_t *to_row, uint32_t dragged))
{
    void *tile = tile_ref->obj;
    uint32_t card = FIELD(uint32_t, tile, 0x50);

    /* the mouse object reports the cursor position through these two slots */
    uint32_t cursor_x = (uint32_t)self;
    uint32_t cursor_y = (uint32_t)tile_ref;
    CALL_THIS(*(uint32_t *)(*(uint32_t *)Mouse_Object + 4), Mouse_Object, &cursor_x, &cursor_y);

    if (*to_row == DECK_ROW_TRUNK) {
        CALL(DeckTable_ChangeCount, self, card, DECK_ROW_TRUNK, 1);
        if ((uint8_t)dragged == 0) {
            tile = tile_ref->obj;
            uint32_t spot_x = FIELD(uint32_t, tile, 0x54);
            uint32_t spot_y = FIELD(uint32_t, tile, 0x58);
            CALL(DeckTable_AddFlyingTile, &self->flying, card, spot_x, spot_y, 0x384, 0x12c);
        }
    } else {
        uint8_t *new_tile = (uint8_t *)CALL(DeckTable_AddTile, self, card, to_row, 1);
        if (*to_row != from_row) {
            tile = tile_ref->obj;
            uint32_t place_x, place_y;
            if ((uint8_t)dragged == 0) {
                place_y = FIELD(uint32_t, tile, 0x58);
                place_x = FIELD(uint32_t, tile, 0x54);
            } else {
                place_y = FIELD(uint32_t, tile, 0x8c) + cursor_y;
                place_x = FIELD(uint32_t, tile, 0x88) + cursor_x;
            }
            FIELD(uint32_t, new_tile, 0x20) = 0;
            FIELD(uint8_t, new_tile, 0x84) = 1;
            FIELD(uint32_t, new_tile, 0x5c) = place_x;
            FIELD(uint32_t, new_tile, 0x54) = place_x;
            FIELD(uint32_t, new_tile, 0x64) = place_x;
            FIELD(uint32_t, new_tile, 0x60) = place_y;
            FIELD(uint32_t, new_tile, 0x58) = place_y;
            FIELD(uint32_t, new_tile, 0x68) = place_y;
            FIELD(uint32_t, new_tile, 0x80) = 0x100;
            FIELD(uint8_t, new_tile, 0x1d) = 1;
        }
    }

    if (from_row == DECK_ROW_TRUNK) {
        CALL(DeckTable_ChangeCount, self, card, DECK_ROW_TRUNK, -1);
    } else if (*to_row != from_row) {
        CALL(DeckTable_RemoveTile, self, tile_ref, from_row);
    }
}
