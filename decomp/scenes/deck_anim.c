/* Gather and deal animation of the deck */
#include "../types/card_tile.h"
#include "../types/deck_table.h"
#include "../types/trunk_panel.h"

/* number of tiles in one of the first three rows of the table */
static int32_t Row_Count(DeckTable *self, int row) {
    uint32_t first = (uint32_t)self->rows[row].first;
    uint32_t last = (uint32_t)self->rows[row].last;
    if (first == 0) return 0;
    return (int32_t)(last - first) >> 4;
}

static CardTile *Row_Tile(DeckTable *self, int row, int32_t slot) {
    return ((SharedRef *)self->rows[row].first)[slot].obj;
}

/* reload the table, re-sort the trunk list and hide trunk tiles beyond the shown count */
static void ReloadTrunkTiles(DeckTable *self) {
    TrunkPanel *trunk = TrunkPanel_Current;
    int32_t shown;
    DeckTable *deck;
    CALL(DeckTable_Load, (uint32_t)self, 0, 1);
    CALL(TrunkPanel_SortBy, trunk, trunk->sort, 0);
    deck = (DeckTable *)DeckTable_Current;
    if (deck->shown[DECK_ROW_TRUNK].first == NULL) shown = 0;
    else shown = (int32_t)((uint32_t)deck->shown[DECK_ROW_TRUNK].last - (uint32_t)deck->shown[DECK_ROW_TRUNK].first) >> 4;
    if (shown < 10) {
        int32_t offset = shown << 4;
        do {
            uint8_t *tiles = ((DeckTable *)DeckTable_Current)->rows[DECK_ROW_TRUNK].first;
            CardTile *tile;
            offset += sizeof(SharedRef);
            tile = *(CardTile **)(tiles + offset - 0xc);
            tile->base.active = 0;
        } while (offset < 0xa0);
    }
}

static int AllTilesIdle(uint32_t self) {
    DeckTable *table = (DeckTable *)self;
    int idle = 1;
    int row, slot;
    for (row = 0; row < 3; row++) {
        for (slot = 0; slot < Row_Count(table, row); slot++) {
            CardTile *tile = Row_Tile(table, row, slot);
            if ((uint8_t)VCALL(tile, TILE_IS_MOVING) != 0) idle = 0;
        }
    }
    return idle;
}

static void Tile_TurnUp(CardTile *tile) {
    tile->face_wanted &= 0x7fff;
    tile->motion = TILE_GLIDE;
    tile->time = 0;
    tile->moving = 1;
}

static void Tile_TurnDown(CardTile *tile) {
    tile->face &= 0x7fff;
    ((uint8_t *)&tile->face_wanted)[1] |= 0x80;
    tile->motion = TILE_GLIDE;
    tile->moving = 1;
    tile->time = 0x80;
}

/* one step of the row animation, a state machine kept in DeckTable.anim_state */
GAME_FN(0x469fc0, THISCALL, void, DeckTable_StepAnimation, (uint32_t self)) {
    DeckTable *table = (DeckTable *)self;
    int32_t state = table->anim_state;
    int32_t row, slot;
    switch (state) {
    case 1:
        for (row = 0; row < 3; row++) {
            int32_t left = DeckTable_RowRects[row * 4];
            int32_t top = DeckTable_RowRects[row * 4 + 1];
            int32_t right = DeckTable_RowRects[row * 4 + 2];
            int32_t bottom = DeckTable_RowRects[row * 4 + 3];
            for (slot = 0; slot < Row_Count((DeckTable *)self, row); slot++) {
                CardTile *tile = Row_Tile((DeckTable *)self, row, slot);
                int32_t x = ((TrunkPanel_SlideX - left) + right) / 2 + left;
                int32_t y = (bottom - top) / 2 + top;
                CALL(CardTile_SpiralTo, tile, x, y, 0x800);
            }
        }
        table->anim_state = table->anim_state + 1;
        return;
    case 2:
        if (AllTilesIdle((uint32_t)table)) {
            table->anim_state = table->anim_state + 1;
        }
        return;
    case 3:
        ReloadTrunkTiles(table);
        for (row = 0; row < 3; row++) {
            int32_t left = DeckTable_RowRects[row * 4];
            int32_t top = DeckTable_RowRects[row * 4 + 1];
            int32_t right = DeckTable_RowRects[row * 4 + 2];
            int32_t bottom = DeckTable_RowRects[row * 4 + 3];
            for (slot = 0; slot < Row_Count((DeckTable *)self, row); slot++) {
                CardTile *tile = Row_Tile((DeckTable *)self, row, slot);
                int32_t x = ((TrunkPanel_SlideX - left) + right) / 2 + left;
                int32_t y;
                tile->time = 0x100;
                tile->x = x;
                y = (bottom - top) / 2 + top;
                tile->y = y;
                CALL(CardTile_Bounce, Row_Tile((DeckTable *)self, row, slot));
            }
        }
        TrunkPanel_ListStale = 1;
        TrunkPanel_ScrollPending = 0;
        DeckTable_PointedTile = NULL;
        DeckTable_ShowPointed = 0;
        table->anim_state = 0;
        return;
    case 10:
        table->anim_time = -1;
        table->anim_state = table->anim_state + 1;
        return;
    case 0xb:
    case 0xe: {
        int32_t done = 0;
        uint32_t count = (uint32_t)Row_Count((DeckTable *)self, 0);
        uint32_t columns = table->columns;
        uint32_t across = (count + columns - 1) / columns;
        uint32_t step = table->anim_time + 1;
        table->anim_time = step;
        if (step & 1) {
            for (row = 0; row < 3; row++) {
                if (state == 0xb) {
                    if (row == 0) {
                        int32_t half = table->anim_time >> 1;
                        for (slot = 0; slot < (int32_t)across; slot++) {
                            int32_t shown = Row_Count((DeckTable *)self, 0);
                            int32_t cols = table->columns;
                            int32_t index = cols * slot + half;
                            if (index < shown && half < cols) {
                                CardTile *tile = Row_Tile((DeckTable *)self, 0, index);
                                Tile_TurnUp(tile);
                                tile = Row_Tile((DeckTable *)self, 0, index);
                                tile->spiral_at_turn = 0x80;
                            } else {
                                done++;
                            }
                        }
                    } else {
                        int32_t half = table->anim_time >> 1;
                        int32_t shown = Row_Count((DeckTable *)self, row);
                        if (half < shown) {
                            CardTile *tile = Row_Tile((DeckTable *)self, row, half);
                            Tile_TurnUp(tile);
                            tile = Row_Tile((DeckTable *)self, row, half);
                            tile->spiral_at_turn = 0x80;
                        } else {
                            done++;
                        }
                    }
                } else {
                    int32_t shown = Row_Count((DeckTable *)self, row);
                    int32_t cols = table->columns;
                    if (cols > shown) cols = shown;
                    if (row == 0) {
                        int32_t half = table->anim_time >> 1;
                        for (slot = 0; slot < (int32_t)across; slot++) {
                            int32_t index = (slot * table->columns - half) - 1 + cols;
                            if (index < Row_Count((DeckTable *)self, 0) && half < cols) {
                                CardTile *tile = Row_Tile((DeckTable *)self, 0, index);
                                Tile_TurnDown(tile);
                            } else {
                                done++;
                            }
                        }
                    } else {
                        int32_t half = table->anim_time >> 1;
                        if (half < shown) {
                            CardTile *tile = Row_Tile((DeckTable *)self, row, shown - half - 1);
                            Tile_TurnDown(tile);
                        } else {
                            done++;
                        }
                    }
                }
            }
        }
        if (done == (int32_t)(across + 2)) {
            table->anim_state = table->anim_state + 1;
        }
        return;
    }
    case 0xc: {
        int settled = 1;
        for (row = 0; row < 3; row++) {
            for (slot = 0; slot < Row_Count((DeckTable *)self, row); slot++) {
                CardTile *tile = Row_Tile((DeckTable *)self, row, slot);
                if (tile->motion != 4) settled = 0;
            }
        }
        if (settled) {
            int32_t current = table->anim_state;
            table->anim_time = -1;
            table->anim_state = current + 1;
        }
        return;
    }
    case 0xd:
        ReloadTrunkTiles(table);
        TrunkPanel_ListStale = 1;
        TrunkPanel_ScrollPending = 0;
        DeckTable_PointedTile = NULL;
        DeckTable_ShowPointed = 0;
        for (row = 0; row < 3; row++) {
            for (slot = 0; slot < Row_Count((DeckTable *)self, row); slot++) {
                CardTile *tile = Row_Tile((DeckTable *)self, row, slot);
                Tile_TurnDown(tile);
                tile = Row_Tile((DeckTable *)self, row, slot);
                tile->time = 0x60;
                tile = Row_Tile((DeckTable *)self, row, slot);
                tile->spiral_at_turn = 0x80;
            }
        }
        table->anim_state = table->anim_state + 1;
        return;
    case 0xf:
        if (AllTilesIdle((uint32_t)table)) {
            table->anim_state = 0;
        }
        return;
    default:
        return;
    }
}
