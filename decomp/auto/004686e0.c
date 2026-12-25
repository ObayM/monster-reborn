#include "../types/card_tile.h"
#include "../types/deck_table.h"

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
