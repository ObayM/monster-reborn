/* Moving cards between lists */
#include "../types/card_tile.h"
#include "../types/deck_table.h"
#include "../types/side_balance.h"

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

/* builds a card tile that flies from x,y to to_x,to_y and queues it in the flying tiles */
GAME_FN(0x466f90, THISCALL, uint32_t, DeckTable_AddFlyingTile,
        (Vector *self, uint32_t card, int32_t x, int32_t y, int32_t to_x, int32_t to_y))
{
    volatile CardTile *tile = (volatile CardTile *)CALL(Mem_Alloc, sizeof(CardTile));
    SharedRef ref;

    if (tile) {
        CALL(ScreenObject_Construct, (uint8_t *)tile, 1);
        CALL(CardArt_ConstructBase, (uint8_t *)&tile->sprite);

        tile->sprite.card = -1;
        tile->spiral_at_turn = -1;
        uint16_t face_wanted = tile->face_wanted;
        tile->to_x = 0;
        tile->from_x = 0;
        uint16_t face = tile->face;
        tile->remove = 0;
        tile->base.vtbl = ADDR(CardTile_Vtable);
        tile->x = 0;
        tile->y = 0;
        tile->to_y = 0;
        tile->from_y = 0;
        tile->scale = 0x10000;
        tile->angle = 0;
        tile->time = 0;
        tile->moving = 0;
        tile->face_wanted = (face_wanted & 0x3fc0) | 0x8014;
        tile->face = (face & 0x3ffe) | 0x8000;
        tile->base.layer = 3000;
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

    tile->to_x = to_x;
    tile->x = x;
    tile->y = y;
    tile->motion = TILE_GLIDE;
    tile->moving = 1;
    tile->to_y = to_y;
    tile->from_x = x;
    tile->from_y = y;
    tile->time = 0;

    ref.obj = NULL;
    ref.vtbl = ADDR(TileRef_Vtable);
    ref.prev = NULL;
    ref.next = NULL;

    CALL_THIS(GAME_VAR(uint32_t, ADDR(TileRef_Vtable) + 0x4), &ref);

    if (tile) {
        ref.obj = (void *)tile;
        ref.prev = &ref;
        ref.next = &ref;
    }

    CALL(Vector_InsertTileRefs, self, self->last, 1, &ref);

    ref.vtbl = ADDR(TileRef_Vtable);
    return CALL(SharedRef_Release, &ref);
}

/* Moves count cards between the main and side deck rows, refusing to unbalance the side deck by more than 15. */
GAME_FN(0x468640, THISCALL, uint32_t, DeckTable_ChangeSideBalance,
    (DeckTable *self, int32_t from_row, int32_t count, uint32_t *opened_dialog)) {
    CALL(DeckTable_HasRoom, self, from_row, count);

    if (self->mode != 1 || from_row == DECK_ROW_TRUNK) {
        return 0;
    }

    int32_t delta = (from_row != 0 ? 1 : -1) * count;
    SideBalance *balance = (SideBalance *)self->side_counter.obj;
    int32_t new_balance = balance->balance + delta;

    if (new_balance <= 15 && new_balance >= -15) {
        if (delta > 0) {
            CALL(SideBalance_Add, balance, count);
        } else if (delta < 0) {
            CALL(SideBalance_Subtract, balance, count);
        }
        return 1;
    }

    CALL(WindowStack_Open, DialogList_Current, 6, 400, 300);
    *opened_dialog = 1;
    return 0;
}

/* this function's stack frame: the list of card numbers that goes into the undo step, and the next one to add */
typedef struct MoveFrame {
    uint8_t unknown_00[0x10];
    OwnedPtr number;            /* 0x10 */
    Vector cards;               /* 0x18 */
} MoveFrame;

/* Moves every picked card in the source row to another row as one undoable step. */
GAME_FN(0x4686e0, THISCALL, void, DeckTable_MovePicked, (DeckTable *self, uint32_t to_row, uint8_t *dragged, uint32_t *dialog, uint32_t keep_pickup)) {
    uint32_t move_count = 0;
    SharedRef *ref = (SharedRef *)self->rows[self->source_row].first;
    SharedRef *end = (SharedRef *)self->rows[self->source_row].last;
    while (ref != end) {
        CardTile *tile = (CardTile *)ref->obj;
        if (tile->picked != 0 || (uint32_t)DeckTable_PointedTile == (uint32_t)tile) {
            if (CALL(Card_GetLimit, tile->card) == 0) {
                CALL(WindowStack_Open, DeckEdit_Current + 0x61d4, 0xa, 400, 300);
                CALL(Sound_Play, 0x10000001, 0);
                uint32_t pointer = Pointer_Object;
                FIELD(uint32_t, pointer, 0x108) = 0;
                FIELD(uint8_t, pointer, 0x10c) = 1;
            }
            if ((uint8_t)CALL(DeckTable_CanMoveCard, self,
                              ((CardTile *)ref->obj)->card, self->source_row, *(uint32_t *)to_row))
                move_count++;
        }
        ref++;
        end = (SharedRef *)self->rows[self->source_row].last;
    }

    uint8_t room = (uint8_t)CALL(DeckTable_HasRoom, self, *(uint32_t *)to_row, move_count);
    if (self->mode == 1) {
        if (CALL(DeckTable_ChangeSideBalance, self, *(uint32_t *)to_row, move_count, dialog) == 0)
            return;
    }
    if (room == 0)
        return;

    uint32_t row = FIELD(uint32_t, self, 0x204);
    uint32_t moved = 0;
    MoveFrame *frame = (MoveFrame *)guest_frame();
    uint8_t *slot = (uint8_t *)&frame->number;
    uint8_t *cards = (uint8_t *)&frame->cards;

    uint8_t *row_base = (uint8_t *)self + (row << 4);
    uint8_t *tile_ref = (uint8_t *)FIELD(uint32_t, row_base, 0x24);

    cards[0] = (uint8_t)keep_pickup;
    FIELD(uint32_t, cards, 4) = 0;
    FIELD(uint32_t, cards, 8) = 0;
    FIELD(uint32_t, cards, 12) = 0;
    uint8_t *row_end = (uint8_t *)FIELD(uint32_t, row_base, 0x28);

    while (tile_ref != row_end) {
        CardTile *tile = (CardTile *)((SharedRef *)tile_ref)->obj;
        int picked = tile->picked != 0 || (uint32_t)DeckTable_PointedTile == (uint32_t)tile;
        uint8_t can = 0;

        if (picked)
            can = (uint8_t)CALL(DeckTable_CanMoveCard, self, tile->card, self->source_row, *(uint32_t *)to_row);

        if (!picked || can == 0) {
            tile_ref += 0x10;
        } else {
            CardTile *held = (CardTile *)((SharedRef *)tile_ref)->obj;
            if (held->picked != 0)
                held->picked = 0;

            uint32_t number = CALL(Mem_Alloc, 4);
            if (number != 0)
                *(uint32_t *)number = ((CardTile *)((SharedRef *)tile_ref)->obj)->card;

            FIELD(uint32_t, slot, 4) = number;
            slot[0] = number != 0;
            CALL(Vector_InsertOwned, cards, FIELD(uint32_t, cards, 8), 1, slot);
            if (slot[0] != 0)
                CALL(Mem_Free, FIELD(uint32_t, slot, 4));

            CALL(DeckTable_MoveTile, self, self->source_row, tile_ref, to_row, *dragged);
            moved++;
            /* a tile stays in the trunk */
            if (self->source_row == DECK_ROW_TRUNK)
                tile_ref += 0x10;
        }

        row = FIELD(uint32_t, self, 0x204);
        row_end = (uint8_t *)FIELD(uint32_t, (uint8_t *)self + (row << 4), 0x28);
    }

    if (moved != 0) {
        uint32_t dest = *(uint32_t *)to_row;
        uint32_t from = FIELD(uint32_t, self, 0x204);
        uint32_t undo_cards[4] = {0, 0, 0, 0};

        CALL(UndoStep_MoveCards, undo_cards, cards);
        CALL_FAST(AT_UndoRing_Push, &self->undo, cards,
                  undo_cards[0], undo_cards[1], undo_cards[2], undo_cards[3],
                  from, dest);

        CALL(DeckTable_LayoutRow, self, self->source_row);
        CALL(DeckTable_LayoutRow, self, *(uint32_t *)to_row);

        if ((uint8_t)keep_pickup == 0) {
            DeckTable_SelectedTile = 0;
            self->held = 0;
            self->holding = 0;
        }

        DeckTable_TrunkChanged = 1;
        CALL(Sound_Play, 0x1000000f, 0);
    }

    uint8_t *entry = (uint8_t *)FIELD(uint32_t, cards, 4);
    uint8_t *cards_end = (uint8_t *)FIELD(uint32_t, cards, 8);
    for (; entry != cards_end; entry += 8) {
        if (*entry != 0)
            CALL(Mem_Free, FIELD(uint32_t, entry, 4));
    }
    CALL(Mem_Free, FIELD(uint32_t, cards, 4));
}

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
