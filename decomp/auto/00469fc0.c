#include "../decomp.h"

/* one step of the row animation, a state machine kept in DeckTable.anim_state */
/* number of tiles in one of the first three rows of the table */
static int32_t Row_Count(uint32_t self, int row) {
    uint32_t first = *(uint32_t *)(self + 0x24 + row * 0x10);
    uint32_t last = *(uint32_t *)(self + 0x28 + row * 0x10);
    if (first == 0) return 0;
    return (int32_t)(last - first) >> 4;
}

static uint32_t Row_Tile(uint32_t self, int row, int32_t slot) {
    uint32_t first = *(uint32_t *)(self + 0x24 + row * 0x10);
    return *(uint32_t *)(first + slot * 16 + 4);
}

/* reload the table, re-sort the trunk list and hide trunk tiles beyond the shown count */
static void ReloadTrunkTiles(uint32_t self) {
    uint32_t trunk = (uint32_t)TrunkPanel_Current;
    int32_t shown;
    uint32_t deck;
    CALL(DeckTable_Load, self, 0, 1);
    CALL(TrunkPanel_SortBy, trunk, *(uint32_t *)(trunk + 0x114), 0);
    deck = (uint32_t)DeckTable_Current;
    if (*(uint32_t *)(deck + 0xe4) == 0) shown = 0;
    else shown = (int32_t)(*(uint32_t *)(deck + 0xe8) - *(uint32_t *)(deck + 0xe4)) >> 4;
    if (shown < 10) {
        int32_t offset = shown << 4;
        do {
            uint32_t first = *(uint32_t *)((uint32_t)DeckTable_Current + 0x54);
            uint32_t tile;
            offset += 0x10;
            tile = *(uint32_t *)(first + offset - 0xc);
            *(uint8_t *)(tile + 4) = 0;
        } while (offset < 0xa0);
    }
}

static int AllTilesIdle(uint32_t self) {
    int idle = 1;
    int row, slot;
    for (row = 0; row < 3; row++) {
        for (slot = 0; slot < Row_Count(self, row); slot++) {
            uint32_t tile = Row_Tile(self, row, slot);
            uint32_t fn = *(uint32_t *)(*(uint32_t *)tile + 4);
            if ((uint8_t)CALL_THIS(fn, tile) != 0) idle = 0;
        }
    }
    return idle;
}

GAME_FN(0x469fc0, THISCALL, void, DeckTable_StepAnimation, (uint32_t self)) {
    int32_t state = *(int32_t *)(self + 0x1ac);
    int32_t row, slot;
    switch (state) {
    case 1:
        for (row = 0; row < 3; row++) {
            int32_t left = GAME_VAR(int32_t, ADDR(DeckTable_RowRects) + row * 0x10);
            int32_t top = GAME_VAR(int32_t, 0x5db664 + row * 0x10);
            int32_t right = GAME_VAR(int32_t, 0x5db668 + row * 0x10);
            int32_t bottom = GAME_VAR(int32_t, 0x5db66c + row * 0x10);
            for (slot = 0; slot < Row_Count(self, row); slot++) {
                uint32_t tile = Row_Tile(self, row, slot);
                int32_t x = ((TrunkPanel_SlideX - left) + right) / 2 + left;
                int32_t y = (bottom - top) / 2 + top;
                CALL(CardTile_SpiralTo, tile, x, y, 0x800);
            }
        }
        *(int32_t *)(self + 0x1ac) = *(int32_t *)(self + 0x1ac) + 1;
        return;
    case 2:
        if (AllTilesIdle(self)) {
            *(int32_t *)(self + 0x1ac) = *(int32_t *)(self + 0x1ac) + 1;
        }
        return;
    case 3:
        ReloadTrunkTiles(self);
        for (row = 0; row < 3; row++) {
            int32_t left = GAME_VAR(int32_t, ADDR(DeckTable_RowRects) + row * 0x10);
            int32_t top = GAME_VAR(int32_t, 0x5db664 + row * 0x10);
            int32_t right = GAME_VAR(int32_t, 0x5db668 + row * 0x10);
            int32_t bottom = GAME_VAR(int32_t, 0x5db66c + row * 0x10);
            for (slot = 0; slot < Row_Count(self, row); slot++) {
                uint32_t tile = Row_Tile(self, row, slot);
                int32_t x = ((TrunkPanel_SlideX - left) + right) / 2 + left;
                int32_t y;
                *(uint32_t *)(tile + 0x80) = 0x100;
                *(int32_t *)(tile + 0x54) = x;
                y = (bottom - top) / 2 + top;
                *(int32_t *)(tile + 0x58) = y;
                CALL(CardTile_Bounce, Row_Tile(self, row, slot));
            }
        }
        TrunkPanel_ListStale = 1;
        TrunkPanel_ScrollPending = 0;
        DeckTable_PointedTile = NULL;
        DeckTable_ShowPointed = 0;
        *(int32_t *)(self + 0x1ac) = 0;
        return;
    case 10:
        *(int32_t *)(self + 0x1b0) = -1;
        *(int32_t *)(self + 0x1ac) = *(int32_t *)(self + 0x1ac) + 1;
        return;
    case 0xb:
    case 0xe: {
        int32_t done = 0;
        uint32_t count = (uint32_t)Row_Count(self, 0);
        uint32_t columns = *(uint32_t *)(self + 0x1b4);
        uint32_t across = (count + columns - 1) / columns;
        uint32_t step = *(uint32_t *)(self + 0x1b0) + 1;
        *(uint32_t *)(self + 0x1b0) = step;
        if (step & 1) {
            for (row = 0; row < 3; row++) {
                if (state == 0xb) {
                    if (row == 0) {
                        int32_t half = *(int32_t *)(self + 0x1b0) >> 1;
                        for (slot = 0; slot < (int32_t)across; slot++) {
                            int32_t shown = Row_Count(self, 0);
                            int32_t cols = *(int32_t *)(self + 0x1b4);
                            int32_t index = cols * slot + half;
                            if (index < shown && half < cols) {
                                uint32_t tile = Row_Tile(self, 0, index);
                                *(uint16_t *)(tile + 0x6e) &= 0x7fff;
                                *(uint32_t *)(tile + 0x20) = 0;
                                *(uint32_t *)(tile + 0x80) = 0;
                                *(uint8_t *)(tile + 0x84) = 1;
                                tile = Row_Tile(self, 0, index);
                                *(uint32_t *)(tile + 0x70) = 0x80;
                            } else {
                                done++;
                            }
                        }
                    } else {
                        int32_t half = *(int32_t *)(self + 0x1b0) >> 1;
                        int32_t shown = Row_Count(self, row);
                        if (half < shown) {
                            uint32_t tile = Row_Tile(self, row, half);
                            *(uint16_t *)(tile + 0x6e) &= 0x7fff;
                            *(uint32_t *)(tile + 0x20) = 0;
                            *(uint32_t *)(tile + 0x80) = 0;
                            *(uint8_t *)(tile + 0x84) = 1;
                            tile = Row_Tile(self, row, half);
                            *(uint32_t *)(tile + 0x70) = 0x80;
                        } else {
                            done++;
                        }
                    }
                } else {
                    int32_t shown = Row_Count(self, row);
                    int32_t cols = *(int32_t *)(self + 0x1b4);
                    if (cols > shown) cols = shown;
                    if (row == 0) {
                        int32_t half = *(int32_t *)(self + 0x1b0) >> 1;
                        for (slot = 0; slot < (int32_t)across; slot++) {
                            int32_t index = (slot * *(int32_t *)(self + 0x1b4) - half) - 1 + cols;
                            if (index < Row_Count(self, 0) && half < cols) {
                                uint32_t tile = Row_Tile(self, 0, index);
                                *(uint16_t *)(tile + 0x6c) &= 0x7fff;
                                *(uint8_t *)(tile + 0x6f) |= 0x80;
                                *(uint32_t *)(tile + 0x20) = 0;
                                *(uint8_t *)(tile + 0x84) = 1;
                                *(uint32_t *)(tile + 0x80) = 0x80;
                            } else {
                                done++;
                            }
                        }
                    } else {
                        int32_t half = *(int32_t *)(self + 0x1b0) >> 1;
                        if (half < shown) {
                            uint32_t tile = Row_Tile(self, row, shown - half - 1);
                            *(uint16_t *)(tile + 0x6c) &= 0x7fff;
                            *(uint8_t *)(tile + 0x6f) |= 0x80;
                            *(uint32_t *)(tile + 0x20) = 0;
                            *(uint8_t *)(tile + 0x84) = 1;
                            *(uint32_t *)(tile + 0x80) = 0x80;
                        } else {
                            done++;
                        }
                    }
                }
            }
        }
        if (done == (int32_t)(across + 2)) {
            *(int32_t *)(self + 0x1ac) = *(int32_t *)(self + 0x1ac) + 1;
        }
        return;
    }
    case 0xc: {
        int settled = 1;
        for (row = 0; row < 3; row++) {
            for (slot = 0; slot < Row_Count(self, row); slot++) {
                uint32_t tile = Row_Tile(self, row, slot);
                if (*(int32_t *)(tile + 0x20) != 4) settled = 0;
            }
        }
        if (settled) {
            int32_t current = *(int32_t *)(self + 0x1ac);
            *(int32_t *)(self + 0x1b0) = -1;
            *(int32_t *)(self + 0x1ac) = current + 1;
        }
        return;
    }
    case 0xd:
        ReloadTrunkTiles(self);
        TrunkPanel_ListStale = 1;
        TrunkPanel_ScrollPending = 0;
        DeckTable_PointedTile = NULL;
        DeckTable_ShowPointed = 0;
        for (row = 0; row < 3; row++) {
            for (slot = 0; slot < Row_Count(self, row); slot++) {
                uint32_t tile = Row_Tile(self, row, slot);
                *(uint16_t *)(tile + 0x6c) &= 0x7fff;
                *(uint8_t *)(tile + 0x6f) |= 0x80;
                *(uint32_t *)(tile + 0x20) = 0;
                *(uint8_t *)(tile + 0x84) = 1;
                *(uint32_t *)(tile + 0x80) = 0x80;
                tile = Row_Tile(self, row, slot);
                *(uint32_t *)(tile + 0x80) = 0x60;
                tile = Row_Tile(self, row, slot);
                *(uint32_t *)(tile + 0x70) = 0x80;
            }
        }
        *(int32_t *)(self + 0x1ac) = *(int32_t *)(self + 0x1ac) + 1;
        return;
    case 0xf:
        if (AllTilesIdle(self)) {
            *(int32_t *)(self + 0x1ac) = 0;
        }
        return;
    default:
        return;
    }
}
