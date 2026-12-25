#include "../types/card_tile.h"
#include "../types/deck_table.h"

/* this function's stack frame: what is handed to callees by address */
typedef struct UndoFrame {
    uint8_t unknown_00[0x0c];
    uint32_t remove_row;        /* 0x0c  the row the cards are taken out of */
    uint32_t add_row;           /* 0x10  the row they are put into */
    uint32_t step;              /* 0x14 */
    uint8_t unknown_18[0x28];
    uint32_t count;             /* 0x40 */
} UndoFrame;

/* applies one step of the undo ring: takes its cards out of one row and puts them into the other */
GAME_FN(0x4689c0, THISCALL, void, DeckTable_UndoOrRedo, (DeckTable *self, uint32_t which))
{
    uint8_t redo = (uint8_t)which;
    uint32_t step;

    if (redo != 0)
        step = CALL(UndoRing_StepForward, &self->undo);
    else
        step = CALL(UndoRing_StepBack, &self->undo);

    if (step == 0)
        return;

    UndoFrame *frame = (UndoFrame *)guest_frame();
    uint32_t *remove_slot = &frame->remove_row;
    uint32_t *add_slot = &frame->add_row;
    uint32_t *step_slot = &frame->step;
    uint32_t *count_slot = &frame->count;

    *step_slot = step;

    uint32_t add_row, remove_row;
    if (redo != 0) {
        add_row = ((UndoStep *)step)->to_row;
        remove_row = ((UndoStep *)step)->from_row;
    } else {
        add_row = ((UndoStep *)step)->from_row;
        remove_row = ((UndoStep *)step)->to_row;
    }
    *add_slot = add_row;
    *remove_slot = remove_row;

    int32_t count = 0;
    Vector *cards = &((UndoStep *)step)->cards;
    if (cards->first != 0)
        count = ((int32_t)cards->last - (int32_t)cards->first) >> 3;
    *count_slot = (uint32_t)count;

    if (count > 0) {
        uint32_t tiles[4];  /* tiles[0] also keeps the position of the last tile taken out */
        tiles[0] = ORIG_STACK(uint32_t, 0x2c);
        uint32_t y = ORIG_STACK(uint32_t, 0x1c);

        int32_t offset = 0;
        int32_t index = 1;

        for (;;) {
            uint32_t entry = FIELD(uint32_t, *step_slot, 4) + (uint32_t)offset;    /* &step->cards.first[i] */
            int32_t duplicates = 0;
            int32_t matches = 0;
            uint32_t card = *FIELD(uint32_t *, entry, 4);

            /* the same card again, further down the list */
            if (index < count) {
                uint32_t next = entry + 0xc;
                for (int32_t k = index; k < count; k++) {
                    if (card != *FIELD(uint32_t *, next, 0))
                        break;
                    next += 8;
                    duplicates++;
                }
            }

            if (*remove_slot == DECK_ROW_TRUNK) {
                CALL(DeckTable_ChangeCount, self, card, DECK_ROW_TRUNK, -1);
                DeckTable_TrunkChanged = 1;
            } else {
                int found = 0;
                uint32_t row = (uint32_t)self + *remove_slot * sizeof(Vector);    /* rows[] is at 0x20 */
                uint32_t first = FIELD(uint32_t, row, 0x24);
                uint32_t end = FIELD(uint32_t, row, 0x28);
                for (uint32_t tile = first; tile != end; tile += sizeof(SharedRef)) {
                    if (((CardTile *)((SharedRef *)tile)->obj)->card == card) {
                        tiles[1 + matches] = tile;
                        matches++;
                        found = 1;
                    }
                }

                if (found) {
                    SharedRef *taken = (SharedRef *)tiles[matches - duplicates];
                    tiles[0] = ((CardTile *)taken->obj)->x;
                    y = ((CardTile *)taken->obj)->y;
                    CALL(DeckTable_RemoveTile, self, taken, *remove_slot);
                }
            }

            if (*add_slot == DECK_ROW_TRUNK) {
                CALL(DeckTable_ChangeCount, self, card, DECK_ROW_TRUNK, 1);
                DeckTable_TrunkChanged = 1;
                CALL(DeckTable_AddFlyingTile, &self->flying, card, tiles[0], y, 900, 300);
            } else {
                CardTile *added = (CardTile *)CALL(DeckTable_AddTile, self, card, add_slot, 1);
                added->motion = TILE_GLIDE;
                added->moving = 1;

                /* from the trunk it flies in, otherwise it starts where the old one was */
                if (*remove_slot == DECK_ROW_TRUNK) {
                    added->time = 0x100;
                    added->from_x = 900;
                    added->x = 900;
                    added->to_x = 900;
                    added->from_y = 300;
                    added->y = 300;
                    added->to_y = 300;
                } else {
                    added->from_x = tiles[0];
                    added->x = tiles[0];
                    added->to_x = tiles[0];
                    added->from_y = y;
                    added->y = y;
                    added->to_y = y;
                    added->time = 0x100;
                }
            }

            int32_t last_index = index;
            index++;
            offset += 8;
            if (last_index >= count)
                break;
        }
    }

    if (self->mode == 1)
        CALL(DeckTable_ChangeSideBalance, self, *add_slot, *count_slot, count_slot);

    CALL(DeckTable_LayoutRow, self, *remove_slot);
    CALL(DeckTable_LayoutRow, self, *add_slot);
}
