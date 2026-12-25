#include "../decomp.h"

/* Moves every picked card in the source row to another row as one undoable step. */
GAME_FN(0x4686e0, THISCALL, void, DeckTable_MovePicked, (uint8_t *self, uint32_t to_row, uint32_t dragged, uint32_t dialog, uint32_t keep_pickup)) {
    uint32_t move_count = 0;
    uint32_t row = FIELD(uint32_t, self, 0x204);
    uint8_t *row_base = self + (row << 4);
    uint8_t *tile_ref = (uint8_t *)FIELD(uint32_t, row_base, 0x24);
    uint8_t *row_end = (uint8_t *)FIELD(uint32_t, row_base, 0x28);

    while (tile_ref != row_end) {
        uint32_t tile = FIELD(uint32_t, tile_ref, 4);
        if (FIELD(uint32_t, (void *)tile, 0x44) != 0 || (uint32_t)DeckTable_PointedTile == tile) {
            uint32_t card = FIELD(uint32_t, (void *)tile, 0x50);
            if (CALL(Card_GetLimit, card) == 0) {
                CALL(WindowStack_Open, DeckEdit_Current + 0x61d4, 0xa, 0x190, 0x12c);
                CALL(Sound_Play, 0x10000001u, 0);
                uint32_t pointer = Pointer_Object;
                FIELD(uint32_t, (void *)pointer, 0x108) = 0;
                FIELD(uint8_t, (void *)pointer, 0x10c) = 1;
            }

            uint32_t dest = *(uint32_t *)to_row;
            uint32_t from = FIELD(uint32_t, self, 0x204);
            uint32_t picked_tile = FIELD(uint32_t, tile_ref, 4);
            uint32_t card2 = FIELD(uint32_t, (void *)picked_tile, 0x50);
            uint32_t can = CALL(DeckTable_CanMoveCard, self, card2, from, dest);
            if ((uint8_t)can != 0) {
                move_count++;
            }
        }

        tile_ref += 0x10;
        row = FIELD(uint32_t, self, 0x204);
        row_end = (uint8_t *)FIELD(uint32_t, self + (row << 4), 0x28);
    }

    uint8_t room = (uint8_t)CALL(DeckTable_HasRoom, self, *(uint32_t *)to_row, move_count);
    uint8_t no_room = (room == 0);

    if (FIELD(uint32_t, self, 0x8ec) == 1) {
        uint32_t opened = CALL(DeckTable_ChangeSideBalance, self, *(uint32_t *)to_row, move_count, dialog);
        if (opened == 0) {
            return;
        }
    }

    if (no_room) {
        return;
    }

    row = FIELD(uint32_t, self, 0x204);
    uint32_t moved = 0;
    uint8_t *frame = (uint8_t *)guest_frame();
    uint8_t *slot = frame + 0x10;
    uint8_t *cards = frame + 0x18;

    row_base = self + (row << 4);
    tile_ref = (uint8_t *)FIELD(uint32_t, row_base, 0x24);

    cards[0] = (uint8_t)keep_pickup;
    FIELD(uint32_t, cards, 4) = 0;
    FIELD(uint32_t, cards, 8) = 0;
    FIELD(uint32_t, cards, 12) = 0;
    row_end = (uint8_t *)FIELD(uint32_t, row_base, 0x28);

    while (tile_ref != row_end) {
        uint32_t tile = FIELD(uint32_t, tile_ref, 4);
        int picked = (FIELD(uint32_t, (void *)tile, 0x44) != 0 || (uint32_t)DeckTable_PointedTile == tile);
        uint8_t can = 0;

        if (picked) {
            uint32_t from = FIELD(uint32_t, self, 0x204);
            uint32_t card = FIELD(uint32_t, (void *)tile, 0x50);
            can = (uint8_t)CALL(DeckTable_CanMoveCard, self, card, from, *(uint32_t *)to_row);
        }

        if (!picked || can == 0) {
            tile_ref += 0x10;
        } else {
            uint32_t held_tile = FIELD(uint32_t, tile_ref, 4);
            if (FIELD(uint32_t, (void *)held_tile, 0x44) != 0) {
                FIELD(uint32_t, (void *)held_tile, 0x44) = 0;
            }

            uint32_t card_num = CALL(Mem_Alloc, 4);
            if (card_num != 0) {
                uint32_t alloc_tile = FIELD(uint32_t, tile_ref, 4);
                *(uint32_t *)card_num = FIELD(uint32_t, (void *)alloc_tile, 0x50);
            }

            FIELD(uint32_t, slot, 4) = card_num;
            slot[0] = (card_num != 0) ? 1 : 0;

            uint32_t pos = FIELD(uint32_t, cards, 8);
            CALL(Vector_InsertOwned, cards, pos, 1, slot);

            if (slot[0] != 0) {
                CALL(Mem_Free, FIELD(uint32_t, slot, 4));
            }

            uint32_t from = FIELD(uint32_t, self, 0x204);
            CALL(DeckTable_MoveTile, self, from, tile_ref, to_row, *(uint8_t *)dragged);

            moved++;
            if (FIELD(uint32_t, self, 0x204) == 3) {
                tile_ref += 0x10;
            }
        }

        row = FIELD(uint32_t, self, 0x204);
        row_end = (uint8_t *)FIELD(uint32_t, self + (row << 4), 0x28);
    }

    if (moved != 0) {
        uint32_t dest = *(uint32_t *)to_row;
        uint32_t from = FIELD(uint32_t, self, 0x204);
        uint32_t undo_cards[4] = {0, 0, 0, 0};

        CALL(UndoStep_MoveCards, undo_cards, cards);
        CALL_FAST(AT_UndoRing_Push, self + 0x964, cards,
                  undo_cards[0], undo_cards[1], undo_cards[2], undo_cards[3],
                  from, dest);

        CALL(DeckTable_LayoutRow, self, FIELD(uint32_t, self, 0x204));
        CALL(DeckTable_LayoutRow, self, *(uint32_t *)to_row);

        if ((uint8_t)keep_pickup == 0) {
            DeckTable_SelectedTile = 0;
            FIELD(uint32_t, self, 0xbf4) = 0;
            FIELD(uint8_t, self, 0x208) = 0;
        }

        DeckTable_TrunkChanged = 1;
        CALL(Sound_Play, 0x1000000f, 0);
    }

    uint8_t *entry = (uint8_t *)FIELD(uint32_t, cards, 4);
    uint8_t *cards_end = (uint8_t *)FIELD(uint32_t, cards, 8);
    while (entry != cards_end) {
        if (*entry != 0) {
            CALL(Mem_Free, FIELD(uint32_t, entry, 4));
        }
        entry += 8;
    }
    CALL(Mem_Free, FIELD(uint32_t, cards, 4));
}
