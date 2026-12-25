/* Deck size and copy limits */
#include "../types/card_tile.h"
#include "../types/deck_table.h"
#include "../types/duel.h"

/* select the entry in row idx whose tile is the one key points at */
GAME_FN(0x467130, THISCALL, void, DeckTable_SetSelection, (DeckTable *self, int32_t idx, SharedRef *key)) {
    int32_t i = 0;
    int32_t offset = 0;
    for (;;) {
        uint8_t *row = (uint8_t *)self + (idx + 2) * 0x10;  /* self->rows[idx] */
        int32_t first = FIELD(int32_t, row, 4);
        int32_t count;
        if (first == 0) {
            count = 0;
        } else {
            count = (FIELD(int32_t, row, 8) - first) >> 4;
        }
        if (i >= count)
            break;
        {
            int32_t card = FIELD(int32_t, key, 4);
            uint8_t *entries = (uint8_t *)FIELD(uint32_t, self, idx * 0x10 + 0x24);
            if (card == FIELD(int32_t, entries, offset + 4)) {
                self->selected = i;
                self->selected_row = idx;
                if (idx == DECK_ROW_TRUNK) {
                    uint8_t *base = (uint8_t *)FIELD(uint32_t, self, 0x54);
                    uint8_t *tile = (uint8_t *)FIELD(uint32_t, base, (i << 4) + 4);
                    self->selected_card = FIELD(int32_t, tile, 0x50);
                }
                self->selected_row = idx;
                return;
            }
        }
        i++;
        offset += 0x10;
    }
}

/* true when a deck has an illegal size, or in side-deck mode while the balance at the side counter is not zero */
GAME_FN(0x4671b0, THISCALL, uint32_t, DeckTable_HasBadSize, (DeckTable *self)) {
    uint32_t mode = self->mode;

    if (mode == 0) {
        Vector *main_row = &self->rows[DECK_ROW_MAIN];
        Vector *side_row = &self->rows[DECK_ROW_SIDE];
        Vector *fusion_row = &self->rows[DECK_ROW_FUSION];
        uint8_t *first;

        first = main_row->first;
        if (first != NULL) {
            int32_t bytes = (int32_t)((uint32_t)(main_row->last - first) & 0xfffffff0u);
            if (bytes > 0x500) return 1;
        }

        first = main_row->first;
        if (first == NULL) return 1;
        {
            int32_t bytes = (int32_t)((uint32_t)(main_row->last - first) & 0xfffffff0u);
            if (bytes < 0x280) return 1;
        }

        first = side_row->first;
        if (first != NULL) {
            int32_t bytes = (int32_t)((uint32_t)(side_row->last - first) & 0xfffffff0u);
            if (bytes > 0xf0) return 1;
        }

        first = fusion_row->first;
        if (first == NULL) return 0;
        {
            int32_t bytes = (int32_t)((uint32_t)(fusion_row->last - first) & 0xfffffff0u);
            if (bytes > 0xf0) return 1;
        }
        return 0;
    }

    if (mode == 1) {
        if (FIELD(uint32_t, self->side_counter.obj, 0x9c) != 0) return 1;
    }
    return 0;
}

/* rebuild the deck from the editor's rows: every card of the main, side and fusion rows is added to the cleared deck */
GAME_FN(0x467240, THISCALL, uint32_t, DeckTable_StoreDeck, (DeckTable *self)) {
    CALL(Deck_Clear);
    uint32_t row = 0;
    do {
        uint8_t *row_cards = (uint8_t *)self + (row + 2) * 0x10;
        int32_t added = 0;
        uint32_t entry_offset = 0;
        for (;;) {
            uint32_t first = *(uint32_t *)(row_cards + 4);
            int32_t count;
            if (first == 0) {
                count = 0;
            } else {
                count = (int32_t)(*(uint32_t *)(row_cards + 8) - first) >> 4;
            }
            if (added >= count) break;
            if (row == 0) {
                uint32_t tile = *(uint32_t *)(*(uint32_t *)((uint8_t *)self + 0x24) + entry_offset + 4);
                CALL(Deck_AddCard, *(uint32_t *)(tile + 0x50));
            } else if (row == 1) {
                uint32_t tile = *(uint32_t *)(*(uint32_t *)((uint8_t *)self + 0x34) + entry_offset + 4);
                CALL(SideDeck_AddCard, *(uint32_t *)(tile + 0x50));
            } else if (row == 2) {
                uint32_t tile = *(uint32_t *)(*(uint32_t *)((uint8_t *)self + 0x44) + entry_offset + 4);
                CALL(FusionDeck_AddCard, *(uint32_t *)(tile + 0x50));
            }
            added++;
            entry_offset += 0x10;
        }
        row++;
    } while ((int32_t)row < 3);
    return 0;
}

static int32_t RowSize(const Vector *row) {
    return row->first ? (int32_t)(row->last - row->first) >> 4 : 0;
}

/* counts the tiles of a card in a deck row. In the trunk it returns how many copies the card's tile keeps */
GAME_FN(0x4672f0, THISCALL, uint32_t, DeckTable_CountCopies, (DeckTable *self, int32_t row, int32_t card)) {
    if (row == DECK_ROW_TRUNK) {
        Vector *trunk = &self->rows[DECK_ROW_TRUNK];
        for (int32_t i = 0; i < RowSize(trunk); i++) {
            CardTile *tile = (CardTile *)((SharedRef *)trunk->first)[i].obj;
            if (tile->card == (uint32_t)card) return ((CardTile *)((SharedRef *)trunk->first)[i].obj)->copies;
        }
        return 0;
    }

    uint32_t matches = 0;
    for (int32_t i = 0; i < RowSize((Vector *)self + (row + 2)); i++) {      /* that is &self->rows[row] */
        CardTile *tile = (CardTile *)((SharedRef *)self->rows[row].first)[i].obj;
        if (tile->card == (uint32_t)card) matches++;
    }
    return matches;
}

/* how many copies of a card kind sit in one of the deck rows */
static uint32_t Count_Kind_In_Row(void *self, uint32_t row, uint32_t kind) {
    uint32_t id = CALL(Card_FromKind, kind) & 0xffffu;
    return CALL(DeckTable_CountCopies, self, row, id);
}

/* how many copies of a card kind sit in main and side deck together */
static uint32_t Count_Kind_In_Main_And_Side(void *self, uint32_t kind) {
    uint32_t count = Count_Kind_In_Row(self, DECK_ROW_MAIN, kind);
    count += Count_Kind_In_Row(self, DECK_ROW_SIDE, kind);
    return count;
}

/* 1 if this card and its fusion counterpart together stay under the copy limit */
GAME_FN(0x4673b0, THISCALL, uint32_t, DeckTable_IsUnderCopyLimit, (void *self, uint32_t card)) {
    uint32_t copies = CALL(DeckTable_CountCopies, self, DECK_ROW_FUSION, card);
    copies += CALL(DeckTable_CountCopies, self, DECK_ROW_SIDE, card);
    copies += CALL(DeckTable_CountCopies, self, DECK_ROW_MAIN, card);

    uint32_t limit = CALL(Card_GetLimit, card);
    uint16_t kind = CALL(Card_Kind, card) & 0xffffu;

    switch (kind) {
    case KIND_BLUE_EYES_WHITE_DRAGON:
        copies += Count_Kind_In_Main_And_Side(self, KIND_BLUE_EYES_BABY_DRAGON);
        break;
    case KIND_BLUE_EYES_BABY_DRAGON:
        copies += Count_Kind_In_Main_And_Side(self, KIND_BLUE_EYES_WHITE_DRAGON);
        break;

    case KIND_FLAME_SWORDSMAN:
        copies += Count_Kind_In_Row(self, DECK_ROW_FUSION, KIND_FLAME_SWORDSMAN_2);
        break;
    case KIND_FLAME_SWORDSMAN_2:
        copies += Count_Kind_In_Row(self, DECK_ROW_FUSION, KIND_FLAME_SWORDSMAN);
        break;

    case KIND_DARK_MAGICIAN:
        copies += Count_Kind_In_Main_And_Side(self, KIND_SKILLED_DARK_MAGICIAN);
        copies += Count_Kind_In_Main_And_Side(self, KIND_DARK_ERADICATOR_WARLOCK);
        break;
    case KIND_SKILLED_DARK_MAGICIAN:
        copies += Count_Kind_In_Main_And_Side(self, KIND_DARK_MAGICIAN);
        copies += Count_Kind_In_Main_And_Side(self, KIND_DARK_ERADICATOR_WARLOCK);
        break;
    case KIND_DARK_ERADICATOR_WARLOCK:
        copies += Count_Kind_In_Main_And_Side(self, KIND_DARK_MAGICIAN);
        copies += Count_Kind_In_Main_And_Side(self, KIND_SKILLED_DARK_MAGICIAN);
        break;

    case KIND_GAIA_THE_FIERCE_KNIGHT:
        copies += Count_Kind_In_Main_And_Side(self, KIND_GAIA_THE_FIERCE_KNIGHT_2);
        break;
    case KIND_GAIA_THE_FIERCE_KNIGHT_2:
        copies += Count_Kind_In_Main_And_Side(self, KIND_GAIA_THE_FIERCE_KNIGHT);
        break;

    case KIND_CELTIC_GUARDIAN:
        copies += Count_Kind_In_Main_And_Side(self, KIND_CELTIC_GUARDIAN_2);
        break;
    case KIND_CELTIC_GUARDIAN_2:
        copies += Count_Kind_In_Main_And_Side(self, KIND_CELTIC_GUARDIAN);
        break;

    case KIND_KURIBOH:
        copies += Count_Kind_In_Main_And_Side(self, KIND_ARCANA_FORCE_XIV_THE_TEMPERANCE);
        break;
    case KIND_ARCANA_FORCE_XIV_THE_TEMPERANCE:
        copies += Count_Kind_In_Main_And_Side(self, KIND_KURIBOH);
        break;

    case KIND_HARPIE_LADY:
        copies += Count_Kind_In_Main_And_Side(self, KIND_CYBER_HARPIE_LADY);
        break;
    case KIND_CYBER_HARPIE_LADY:
        copies += Count_Kind_In_Main_And_Side(self, KIND_HARPIE_LADY);
        break;

    case KIND_TIGER_AXE:
        copies += Count_Kind_In_Main_And_Side(self, KIND_TIGER_AXE_2);
        break;
    case KIND_TIGER_AXE_2:
        copies += Count_Kind_In_Main_And_Side(self, KIND_TIGER_AXE);
        break;

    case KIND_THOUSAND_DRAGON:
        copies += Count_Kind_In_Row(self, DECK_ROW_FUSION, KIND_THOUSAND_DRAGON_2);
        break;
    case KIND_THOUSAND_DRAGON_2:
        copies += Count_Kind_In_Row(self, DECK_ROW_FUSION, KIND_THOUSAND_DRAGON);
        break;

    case KIND_PENDULUM_MACHINE:
        copies += Count_Kind_In_Main_And_Side(self, KIND_PENDULUM_MACHINE_2);
        break;
    case KIND_PENDULUM_MACHINE_2:
        copies += Count_Kind_In_Main_And_Side(self, KIND_PENDULUM_MACHINE);
        break;

    case KIND_LAUNCHER_SPIDER:
        copies += Count_Kind_In_Main_And_Side(self, KIND_LAUNCHER_SPIDER_2);
        break;
    case KIND_LAUNCHER_SPIDER_2:
        copies += Count_Kind_In_Main_And_Side(self, KIND_LAUNCHER_SPIDER);
        break;

    case KIND_POLYMERIZATION:
        copies += Count_Kind_In_Main_And_Side(self, KIND_SUPER_POLYMERIZATION);
        break;
    case KIND_SUPER_POLYMERIZATION:
        copies += Count_Kind_In_Main_And_Side(self, KIND_POLYMERIZATION);
        break;

    default:
        break;
    }

    return (int32_t)copies < (int32_t)limit;
}

/* 1 if the row is a deck row (only AL is written, upper EAX bits left as they were) */
GAME_FN(0x467900, STDCALL, uint32_t, DeckTable_IsDeckRow, (uint32_t row)) {
    if ((int32_t)row >= 0 && (int32_t)row <= 2) {
        return (row & 0xffffff00u) | 1u;
    }
    return row & 0xffffff00u;
}

/* 1 if a card may move between these rows: fusion cards only into fusion or trunk, and the copy limit must hold */
GAME_FN(0x467920, THISCALL, uint32_t, DeckTable_CanMoveCard, (void *self, uint32_t card, uint32_t from_row, uint32_t to_row)) {
    if (from_row == to_row) {
        return from_row & 0xffffff00u;
    }

    if (to_row != DECK_ROW_TRUNK) {
        if ((CALL_THIS(AT_DeckTable_IsDeckRow, self, from_row) & 0xffu) == 0 ||
            (CALL_THIS(AT_DeckTable_IsDeckRow, self, to_row) & 0xffu) == 0) {
            if (CALL(DeckTable_IsUnderCopyLimit, self, card) == 0) {
                return 0;
            }
        }
    }

    uint32_t frame = (CALL(Card_Frame, card) & 0xffffu) - 2u;

    if (frame == 0) {
        if (to_row != DECK_ROW_FUSION && to_row != DECK_ROW_TRUNK) {
            return 0;
        }
    } else if (to_row == DECK_ROW_FUSION) {
        return frame & 0xffffff00u;
    }

    return (frame & 0xffffff00u) | 1u;
}

/* checks whether a row can take count more cards under the limit for the current mode */
GAME_FN(0x4679b0, THISCALL, uint8_t, DeckTable_HasRoom, (DeckTable *self, int32_t row, int32_t count)) {
    if (row == -1) {
        return 0;
    }
    if (row == DECK_ROW_TRUNK) {
        return 1;
    }
    uint8_t *bytes = (uint8_t *)self;
    uint32_t off = ((uint32_t)(row + 2)) << 4;
    uint32_t begin = FIELD(uint32_t, bytes + off, 4);
    int32_t in_row;
    if (begin == 0) {
        in_row = 0;
    } else {
        in_row = (int32_t)(FIELD(uint32_t, bytes + off, 8) - begin) >> 4;
    }
    uint32_t mode = self->mode;
    uint32_t index = mode + ((uint32_t)row + mode * 2);
    uint32_t total = (uint32_t)in_row + (uint32_t)count;
    uint32_t fits = (uint32_t)((int32_t)total <= DeckTable_RowLimits[index]);
    return (total & ~0xffu) | fits;
}

/* counts the tiles of a row that are marked as picked or are the one pointed at */
GAME_FN(0x467a10, THISCALL, int32_t, DeckTable_CountPickedInRow, (DeckTable *self, int32_t row)) {
    int32_t count = 0;
    SharedRef *slot = (SharedRef *)self->rows[row].first;
    SharedRef *end = (SharedRef *)self->rows[row].last;
    while (slot != end) {
        CardTile *tile = slot->obj;
        if (tile->picked != 0 || DeckTable_PointedTile == tile) {
            count++;
        }
        slot++;
    }
    return count;
}
