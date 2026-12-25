#include "../types/card_tile.h"
#include "../types/deck_table.h"

/* moves a card tile into another row, keeping the trunk count up to date */
GAME_FN(0x466e80, THISCALL, void, DeckTable_MoveTile,
    (DeckTable *self, int32_t from_row, SharedRef *tile_ref, int32_t *to_row, uint32_t dragged))
{
    CardTile *tile = tile_ref->obj;
    uint32_t card = FIELD(uint32_t, tile, 0x50);

    /* the mouse object reports the cursor position through these two slots */
    uint32_t cursor_x = (uint32_t)self;
    uint32_t cursor_y = (uint32_t)tile_ref;
    VCALL(Mouse_Object, 0x04, &cursor_x, &cursor_y);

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
                place_x = FIELD(uint32_t, tile, 0x54);
                place_y = FIELD(uint32_t, tile, 0x58);
            } else {
                place_x = FIELD(uint32_t, tile, 0x88) + cursor_x;
                place_y = FIELD(uint32_t, tile, 0x8c) + cursor_y;
            }

            /* the x/y pairs at 0x54, 0x5c and 0x64 all start out at the drop spot */
            uint32_t *spot = (uint32_t *)(new_tile + 0x54);
            FIELD(uint32_t, new_tile, 0x20) = 0;
            FIELD(uint8_t, new_tile, 0x84) = 1;
            spot[0] = place_x;
            spot[1] = place_y;
            spot[2] = place_x;
            spot[3] = place_y;
            spot[4] = place_x;
            spot[5] = place_y;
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
