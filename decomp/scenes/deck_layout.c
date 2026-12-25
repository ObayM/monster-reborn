/* Placing card tiles in rows */
#include "../types/asset_list.h"
#include "../types/card_tile.h"
#include "../types/deck_table.h"
#include "../pictures.h"

static int32_t Row_Size(Vector *row) {
    if (row->first == NULL)
        return 0;
    return ((int32_t)row->last - (int32_t)row->first) >> 4;
}

/* lays out the cards of one row on a grid and sets their start and target positions */
GAME_FN(0x466290, THISCALL, void, DeckTable_ArrangeRow, (uint32_t self, int32_t idx, uint32_t spacing, uint32_t flag)) {
    DeckTable *table = (DeckTable *)self;
    Vector *row = &table->rows[idx];
    if (Row_Size(row) == 0)
        return;

    int32_t tile_width = 0, tile_height = 0;
    CardTile *first_tile = ((SharedRef *)table->rows[idx].first)->obj;
    uint32_t picture;
    if (first_tile->turn < 0x80)
        picture = 0;
    else
        picture = first_tile->sprite.card;
    uint32_t art = CALL(ImageList_Get, (uint32_t)CardArt_MiniList, picture);
    VCALL(art, SURFACE_GET_SIZE, &tile_width, &tile_height);

    int32_t left = 0, top = 0, right = 0, bottom = 0, line_gap = 0, max_count = 0;
    uint32_t line_count = 0;
    switch (idx) {
    case DECK_ROW_MAIN:
        top = DeckTable_RowRects[1];
        left = DeckTable_RowRects[0];
        right = DeckTable_RowRects[2];
        bottom = DeckTable_RowRects[3];
        line_count = 4; line_gap = 10; max_count = 40;
        break;
    case DECK_ROW_SIDE:
        left = DeckTable_RowRects[4];
        top = DeckTable_RowRects[5];
        right = DeckTable_RowRects[6];
        bottom = DeckTable_RowRects[7];
        line_count = 1; line_gap = 10; max_count = 10;
        break;
    case DECK_ROW_FUSION:
        left = DeckTable_RowRects[8];
        top = DeckTable_RowRects[9];
        right = DeckTable_RowRects[10];
        bottom = DeckTable_RowRects[11];
        line_count = 1; line_gap = 10; max_count = 10;
        break;
    case DECK_ROW_TRUNK: {
        SharedRef *ref = (SharedRef *)table->rows[idx].first;
        if (ref == (SharedRef *)table->rows[idx].last)
            return;
        do {
            CardTile *tile = (ref++)->obj;
            tile->base.active = 1;
        } while (ref != (SharedRef *)table->rows[DECK_ROW_TRUNK].last);
        return;
    }
    default:
        line_gap = (int32_t)spacing;
        break;
    }

    int32_t *inset = (int32_t *)(table->unknown_1c0 + idx * 16);
    int32_t inset_left = inset[0];
    int32_t inset_top = inset[1];
    int32_t inset_right = inset[2];
    int32_t inset_bottom = inset[3];
    int32_t base_x = left + inset_left;
    int32_t base_y = top + inset_top;
    int32_t grid_width = (right + inset_right) - base_x;
    int32_t grid_height = ((bottom + inset_bottom) - base_y) - tile_height;
    int32_t span = grid_width - tile_width;
    int32_t step = (tile_width / 2 + span) / line_gap;

    if (Row_Size(row) > max_count) {
        int32_t recount = Row_Size(row);
        uint32_t per_line = (uint32_t)(recount - 1) / line_count;
        step = (int32_t)((uint32_t)span / per_line);
    }

    if (line_count == 1) {
        line_count = 0;
    } else {
        int32_t last_line = (int32_t)(line_count - 1);
        line_count = (uint32_t)((last_line / 2 + grid_height) / last_line);
    }

    int32_t order = 1;
    if (idx == DECK_ROW_MAIN)
        table->columns = span / step + 1;

    OwnedArray positions;
    positions.vtbl = ADDR(AutoArray_BaseVtable);
    positions.data = NULL;
    positions.owns = 0;

    if ((uint8_t)flag != 0 && idx != DECK_ROW_TRUNK && (uint8_t)spacing == 0) {
        int32_t slot_count = Row_Size(row);
        uint32_t memory = CALL(Mem_Alloc, (uint32_t)(slot_count * 8));
        OwnedArray temp;
        temp.vtbl = ADDR(AutoArray_BaseVtable);
        temp.data = (void *)memory;
        temp.owns = 1;
        CALL(OwnedArray_MoveFrom, &positions, &temp);
        temp.vtbl = ADDR(AutoArray_BaseVtable);
        CALL(AutoArray_Free, &temp);

        int32_t slot_x = 0, slot_y = 0;
        for (int32_t i = 0; i < slot_count; i++) {
            int32_t *points = (int32_t *)positions.data;
            points[i * 2] = tile_width / 2 + slot_x + base_x;
            points[i * 2 + 1] = tile_height / 2 + slot_y + base_y;
            slot_x += step;
            if (slot_x > span) {
                slot_x = 0;
                slot_y += (int32_t)line_count;
            }
        }

        int32_t shown_offset = 0, group_card = -1, slot_index = 0, offset = 0, remaining = slot_count;
        while (remaining > 0) {
            SharedRef *refs = (SharedRef *)table->rows[idx].first;
            CardTile *tile = *(CardTile **)((uint8_t *)refs + offset + 4);
            if (group_card == tile->card) {
                slot_index++;
            } else {
                uint8_t *entries = table->shown[idx].first;
                shown_offset += 0x10;
                CardEntry *entry = *(CardEntry **)(entries + shown_offset - 0xc);
                slot_index = entry->first;
                group_card = entry->card;
            }
            if (tile->base.active != 0) {
                int32_t *points = (int32_t *)positions.data;
                int32_t target_y = points[slot_index * 2 + 1];
                int32_t target_x = points[slot_index * 2];
                tile->motion = 0;
                tile->moving = 1;
                tile->from_x = target_x;
                tile->x = target_x;
                tile->to_x = target_x;
                tile->from_y = target_y;
                tile->y = target_y;
                tile->to_y = target_y;
                tile->time = 0x100;
            }
            offset += 0x10;
            remaining--;
        }
    }

    int32_t x = 0, y = 0, index = 0;
    for (;;) {
        if (index >= Row_Size(row))
            break;
        SharedRef *refs = (SharedRef *)table->rows[idx].first;
        CardTile *tile = refs[index].obj;
        if (tile->base.active != 0) {
            if ((uint8_t)spacing == 0) {
                int32_t target_y = tile_height / 2 + y + base_y;
                int32_t target_x = tile_width / 2 + x + base_x;
                tile->moving = 1;
                tile->to_y = target_y;
                tile->to_x = target_x;
                tile->from_x = tile->x;
                tile->motion = 0;
                tile->from_y = tile->y;
                tile->time = 0;
            } else {
                int32_t target_y = tile_height / 2 + y + base_y;
                int32_t target_x = tile_width / 2 + x + base_x;
                tile->motion = 0;
                tile->moving = 1;
                tile->from_y = target_y;
                tile->from_x = target_x;
                tile->x = target_x;
                tile->to_x = target_x;
                tile->y = target_y;
                tile->to_y = target_y;
                tile->time = 0x100;
            }
            x += step;
            int32_t current = order;
            order++;
            SharedRef *refs2 = (SharedRef *)table->rows[idx].first;
            CardTile *again = refs2[index].obj;
            again->base.layer = current;
            if (x > span) {
                x = 0;
                y += (int32_t)line_count;
            }
        }
        index++;
    }

    positions.vtbl = ADDR(AutoArray_BaseVtable);
    if (positions.data != NULL && positions.owns != 0)
        CALL(Mem_Free, positions.data);
}

/* one tile of a deck row, only the fields this function touches */
typedef struct RowTile {
    uint8_t unknown_00[0x04];
    uint8_t visible;            /* 0x04 */
    uint8_t unknown_05[0x07];
    uint32_t unknown_0c;        /* 0x0c set to 2004 */
    uint8_t unknown_10[0x04];
    uint32_t art;               /* 0x14  number in the mini card picture list */
    uint8_t unknown_18[0x08];
    uint32_t unknown_20;        /* 0x20 cleared */
    uint8_t unknown_24[0x30];
    int32_t x;                  /* 0x54  three positions, all set to the tile's place */
    int32_t y;                  /* 0x58 */
    int32_t x2;                 /* 0x5c */
    int32_t y2;                 /* 0x60 */
    int32_t x3;                 /* 0x64 */
    int32_t y3;                 /* 0x68 */
    uint8_t unknown_6c[0x08];
    int32_t unknown_74;         /* 0x74 */
    uint8_t unknown_78[0x08];
    uint32_t unknown_80;        /* 0x80 set to 0x100 */
    uint8_t flag_84;            /* 0x84 set to 1 */
} RowTile;
_Static_assert(offsetof(RowTile, visible) == 0x04, "RowTile.visible");
_Static_assert(offsetof(RowTile, unknown_0c) == 0x0c, "RowTile.unknown_0c");
_Static_assert(offsetof(RowTile, art) == 0x14, "RowTile.art");
_Static_assert(offsetof(RowTile, x) == 0x54, "RowTile.x");
_Static_assert(offsetof(RowTile, y3) == 0x68, "RowTile.y3");
_Static_assert(offsetof(RowTile, unknown_74) == 0x74, "RowTile.unknown_74");
_Static_assert(offsetof(RowTile, unknown_80) == 0x80, "RowTile.unknown_80");
_Static_assert(offsetof(RowTile, flag_84) == 0x84, "RowTile.flag_84");

/* message 3 lays the trunk row's tiles out in one column, any other message goes to DeckTable_ArrangeRow */
GAME_FN(0x4667c0, THISCALL, void, DeckTable_LayoutRow, (DeckTable *self, int32_t msg)) {
    int32_t height, width;
    int32_t count, y, offset, limit;
    Vector *row;

    if (msg != 3) {
        CALL(DeckTable_ArrangeRow, self, msg, 0, 0);
        return;
    }
    row = &self->rows[DECK_ROW_TRUNK];
    if (row->first == NULL) return;
    if ((((uint32_t)(uintptr_t)row->last - (uint32_t)(uintptr_t)row->first) & 0xfffffff0u) == 0) return;

    {
        RowTile *first_tile = ((SharedRef *)row->first)->obj;
        uint32_t art;
        uint32_t picture;
        if (first_tile->unknown_74 > 0x7f)
            art = first_tile->art;
        else
            art = 0;
        picture = CALL(ImageList_Get, CardArt_MiniList, art);
        VCALL(picture, SURFACE_GET_SIZE, &width, &height);
    }

    count = 0;
    offset = 0;
    y = 0;
    for (;;) {
        uint8_t *first = row->first;
        if (first != NULL && (int32_t)(((uint32_t)(uintptr_t)row->last - (uint32_t)(uintptr_t)first) & 0xfffffff0u) >= 0xa0) {
            limit = 10;
        } else if (first == NULL) {
            limit = 0;
        } else {
            limit = (int32_t)((uint32_t)(uintptr_t)row->last - (uint32_t)(uintptr_t)first) >> 4;
        }
        if (count >= limit) break;

        if (y < 550) {
            RowTile *tile = ((SharedRef *)(row->first + offset))->obj;
            tile->visible = 1;
        }
        {
            RowTile *tile = ((SharedRef *)(row->first + offset))->obj;
            int32_t ny = height / 2 + y + DeckTable_OriginY;
            int32_t nx;
            y += 55;
            nx = width / 2 + DeckTable_ListOriginX;
            tile->unknown_20 = 0;
            tile->flag_84 = 1;
            tile->x2 = nx;
            tile->x = nx;
            tile->x3 = nx;
            tile->y2 = ny;
            tile->y = ny;
            tile->y3 = ny;
            tile->unknown_80 = 0x100;
        }
        {
            RowTile *tile = ((SharedRef *)(row->first + offset))->obj;
            count++;
            offset += 0x10;
            tile->unknown_0c = 0x7d4;
        }
    }
}

/* stands the main, side and fusion rows back up */
GAME_FN(0x466900, THISCALL, void, DeckTable_LayoutDeckRows, (DeckTable *self)) {
    for (int32_t row = 0; row < 3; row++)
        CALL(DeckTable_ArrangeRow, self, row, 0, 0);
}

/* Creates the tile for a trunk card in self->trunk_card if needed and centers it over one trunk cell */
GAME_FN(0x466920, THISCALL, uint32_t, DeckTable_PickUpTrunkCard,
    (DeckTable *self, uint32_t row, uint32_t card, uint32_t line, uint32_t flag)) {
    CardTile *tile;
    if (!self->trunk_card.obj) {
        tile = (CardTile *)CALL(Mem_Alloc, sizeof(CardTile));
        /* original also spills the allocation result into the frame slot at esp+0x18 */
        FIELD(uint32_t, (uint8_t *)guest_frame(), 0x18) = (uint32_t)tile;
        if (tile) {
            CALL(ScreenObject_Construct, tile, 1);
            CALL(CardSprite_Construct, &tile->sprite, 0xffffffff);
            tile->face_wanted = (tile->face_wanted & 0x3fc0) | 0x8014;
            tile->face = (tile->face & 0x3ffe) | 0x8000;
            tile->to_x = 0;
            tile->to_y = 0;
            tile->from_x = 0;
            tile->remove = 0;
            tile->base.vtbl = ADDR(CardTile_Vtable);
            tile->x = 0;
            tile->y = 0;
            tile->from_y = 0;
            tile->scale = 0x10000;
            tile->angle = 0;
            tile->time = 0;
            tile->moving = 0;
            tile->spiral_at_turn = 0xffffffff;
            tile->base.layer = 0x7d3;
            DeckTable_ShowPointed = 1;
            tile->turn = 0x100;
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
        SharedRef *ref = &self->trunk_card;
        VCALL(ref, 4);
        if (tile) {
            ref->obj = tile;
            ref->prev = ref;
            ref->next = ref;
        }
    } else {
        tile = self->trunk_card.obj;
        tile->card = card;
        tile->sprite.card = card;
    }

    tile = self->trunk_card.obj;
    tile->unknown_1e = flag;

    tile = self->trunk_card.obj;
    uint32_t index = tile->turn > 0x7f ? tile->sprite.card : 0;

    Surface *surface = (Surface *)CALL(ImageList_Get, CardArt_MiniList, index);
    VCALL(surface, SURFACE_GET_SIZE, (uint32_t)((uint8_t *)guest_frame() + 0x14), (uint32_t)((uint8_t *)guest_frame() + 0x10));

    tile = self->trunk_card.obj;
    tile->row = row;
    tile = self->trunk_card.obj;
    tile->copies = 1;

    int32_t width = ORIG_STACK(int32_t, 0x14);
    int32_t height = ORIG_STACK(int32_t, 0x10);

    uint32_t y = (uint32_t)line * 55u + GAME_VAR(uint32_t, ADDR(DeckTable_OriginY)) + (uint32_t)(height / 2);
    uint32_t x = (uint32_t)(width / 2) + GAME_VAR(uint32_t, ADDR(DeckTable_ListOriginX));

    tile = self->trunk_card.obj;
    tile->motion = TILE_GLIDE;
    tile->moving = 1;
    tile->from_x = x;
    tile->x = x;
    tile->to_x = x;
    tile->from_y = y;
    tile->y = y;
    tile->to_y = y;
    tile->time = 0x100;
    return x;
}
