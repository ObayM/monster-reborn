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
