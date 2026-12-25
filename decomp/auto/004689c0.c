#include "../types/deck_table.h"

/* applies one step of the undo ring: takes its cards out of one row and puts them into the other */
GAME_FN(0x4689c0, THISCALL, void, DeckTable_UndoOrRedo, (uint32_t self, uint32_t arg))
{
    uint8_t redo = (uint8_t)arg;
    uint32_t step;

    if (redo != 0)
        step = CALL(UndoRing_StepForward, self + 0x964);
    else
        step = CALL(UndoRing_StepBack, self + 0x964);

    if (step == 0)
        return;

    /* the row numbers are handed to callees as pointers, so they live in the guest frame */
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t *remove_slot = (uint32_t *)(frame + 0x0c);  /* the row the cards are taken out of */
    uint32_t *add_slot = (uint32_t *)(frame + 0x10);    /* the row they are put into */
    uint32_t *step_slot = (uint32_t *)(frame + 0x14);
    uint32_t *count_slot = (uint32_t *)(frame + 0x40);

    *step_slot = step;

    uint32_t add_row, remove_row;
    if (redo != 0) {
        add_row = FIELD(uint32_t, step, 0x14);
        remove_row = FIELD(uint32_t, step, 0x10);
    } else {
        add_row = FIELD(uint32_t, step, 0x10);
        remove_row = FIELD(uint32_t, step, 0x14);
    }
    *add_slot = add_row;
    *remove_slot = remove_row;

    int32_t count;
    uint32_t first = FIELD(uint32_t, step, 0x4);
    if (first == 0) {
        count = 0;
    } else {
        count = ((int32_t)FIELD(uint32_t, step, 0x8) - (int32_t)first) >> 3;
    }
    *count_slot = (uint32_t)count;

    if (count > 0) {
        uint32_t tiles[4];  /* tiles[0] also keeps the position of the last tile taken out */
        tiles[0] = ORIG_STACK(uint32_t, 0x2c);
        uint32_t y = ORIG_STACK(uint32_t, 0x1c);

        int32_t offset = 0;
        int32_t index = 1;

        for (;;) {
            uint32_t cur_step = *step_slot;
            uint32_t entry = FIELD(uint32_t, cur_step, 0x4) + (uint32_t)offset;
            int32_t duplicates = 0;
            int32_t matches = 0;

            uint32_t number = FIELD(uint32_t, entry, 0x4);
            uint32_t card = FIELD(uint32_t, number, 0x0);

            if (index < count) {
                uint32_t next = entry + 0xc;
                int32_t k = index;
                while (k < count) {
                    uint32_t next_number = FIELD(uint32_t, next, 0x0);
                    if (card != FIELD(uint32_t, next_number, 0x0))
                        break;
                    next += 8;
                    duplicates++;
                    k++;
                }
            }

            if (*remove_slot == DECK_ROW_TRUNK) {
                CALL(DeckTable_ChangeCount, self, card, DECK_ROW_TRUNK, -1);
                DeckTable_TrunkChanged = 1;
            } else {
                int found = 0;
                uint32_t row = self + (*remove_slot) * 16u;
                uint32_t row_first = FIELD(uint32_t, row, 0x24);
                uint32_t row_last = FIELD(uint32_t, row, 0x28);
                uint32_t tile = row_first;

                while (tile != row_last) {
                    uint32_t tile_obj = FIELD(uint32_t, tile, 0x4);
                    if (FIELD(uint32_t, tile_obj, 0x50) == card) {
                        tiles[1 + matches] = tile;
                        matches++;
                        found = 1;
                    }
                    tile += 0x10;
                }

                if (found) {
                    uint32_t matched_tile = tiles[matches - duplicates];
                    uint32_t matched_obj = FIELD(uint32_t, matched_tile, 0x4);
                    tiles[0] = FIELD(uint32_t, matched_obj, 0x54);
                    y = FIELD(uint32_t, matched_obj, 0x58);
                    CALL(DeckTable_RemoveTile, self, matched_tile, *remove_slot);
                }
            }

            if (*add_slot == DECK_ROW_TRUNK) {
                CALL(DeckTable_ChangeCount, self, card, DECK_ROW_TRUNK, 1);
                DeckTable_TrunkChanged = 1;
                CALL(DeckTable_AddFlyingTile, self + 0xbe0, card, tiles[0], y, 900, 300);
            } else {
                uint32_t new_tile = CALL(DeckTable_AddTile, self, card, (uint32_t)add_slot, 1);
                FIELD(uint32_t, new_tile, 0x20) = 0;
                FIELD(uint8_t, new_tile, 0x84) = 1;

                if (*remove_slot == DECK_ROW_TRUNK) {
                    FIELD(uint32_t, new_tile, 0x80) = 0x100;
                    FIELD(uint32_t, new_tile, 0x5c) = 900;
                    FIELD(uint32_t, new_tile, 0x54) = 900;
                    FIELD(uint32_t, new_tile, 0x64) = 900;
                    FIELD(uint32_t, new_tile, 0x60) = 300;
                    FIELD(uint32_t, new_tile, 0x58) = 300;
                    FIELD(uint32_t, new_tile, 0x68) = 300;
                } else {
                    FIELD(uint32_t, new_tile, 0x5c) = tiles[0];
                    FIELD(uint32_t, new_tile, 0x54) = tiles[0];
                    FIELD(uint32_t, new_tile, 0x64) = tiles[0];
                    FIELD(uint32_t, new_tile, 0x60) = y;
                    FIELD(uint32_t, new_tile, 0x58) = y;
                    FIELD(uint32_t, new_tile, 0x68) = y;
                    FIELD(uint32_t, new_tile, 0x80) = 0x100;
                }
            }

            int32_t last_index = index;
            index++;
            offset += 8;
            if (last_index >= count)
                break;
        }
    }

    if (FIELD(uint32_t, self, 0x8ec) == 1) {
        uint32_t add_row_final = *add_slot;
        uint32_t count_final = *count_slot;
        CALL(DeckTable_ChangeSideBalance, self, add_row_final, count_final, (uint32_t)count_slot);
    }

    CALL(DeckTable_LayoutRow, self, *remove_slot);
    CALL(DeckTable_LayoutRow, self, *add_slot);
}
