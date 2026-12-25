/* Filling the table from the deck and trunk */
#include "../types/deck_table.h"

/* strlen of the empty text the type-ahead is set to */
static uint32_t DeckTable_BlankLength(void)
{
    const uint8_t *text = (const uint8_t *)ADDR(String_Blank);
    uint32_t length = 0;
    while (text[length] != 0) {
        length++;
    }
    return length;
}

/* fills the four rows, or three in mode 1 (no trunk), and clears what the type-ahead has typed */
GAME_FN(0x463d60, THISCALL, void, DeckTable_Load, (DeckTable *self, uint32_t mode, uint32_t sort_trunk)) {
    uint8_t *b = (uint8_t *)self;
    uint8_t *frame = (uint8_t *)guest_frame();
    int32_t *row = (int32_t *)(frame + 0x10);
    int32_t *rows = (int32_t *)(frame + 0x14);
    uint32_t *search_slot = (uint32_t *)(frame + 0x18);
    uint32_t *length_slot = (uint32_t *)(frame + 0x2c);

    *row = 0;
    *rows = 4;
    self->mode = mode;

    if (mode == 1) {
        uint32_t memory = CALL(Mem_Alloc, 0x3f8);
        *length_slot = memory;
        uint32_t balance = memory ? CALL(SideBalance_Construct, memory) : 0;
        SharedRef *ref = &self->side_counter;
        VCALL(ref, 0x04);
        if (balance) {
            ref->obj = (void *)balance;
            ref->prev = ref;
            ref->next = ref;
        }
        *rows = 3;
    }

    DeckTable_PointedTile = NULL;
    DeckTable_ShowPointed = 0;
    CALL(DeckTable_Clear, self);
    DeckTable_SelectedTile = 0;
    self->held = 0;
    self->holding = 0;
    *row = 0;

    if (*rows > 0) {
        do {
            int32_t current = *row;
            if ((uint32_t)current > DECK_ROW_TRUNK) {
                goto other_row;
            }

            if (current == DECK_ROW_MAIN) {
                int32_t count = (uint16_t)GAME_VAR(uint32_t, ADDR(Deck_MainCount));
                CALL(DeckTable_ReserveRow, self, DECK_ROW_MAIN, count);
                for (int32_t i = 0; i < count; i++) {
                    CALL(DeckTable_AddTile, self, (&Deck_Main)[i], row, 1);
                }
                CALL(DeckTable_ResetSort, self, DECK_ROW_MAIN);
            } else if (current == DECK_ROW_SIDE) {
                int32_t count = Deck_SideCount;
                CALL(DeckTable_ReserveRow, self, DECK_ROW_SIDE, count);
                for (int32_t i = 0; i < count; i++) {
                    CALL(DeckTable_AddTile, self, (&Deck_Side)[i], row, 1);
                }
                CALL(DeckTable_ResetSort, self, DECK_ROW_SIDE);
            } else if (current == DECK_ROW_FUSION) {
                int32_t count = (uint16_t)GAME_VAR(uint32_t, ADDR(Deck_FusionCount));
                CALL(DeckTable_ReserveRow, self, DECK_ROW_FUSION, count);
                for (int32_t i = 0; i < count; i++) {
                    CALL(DeckTable_AddTile, self, (&Deck_Fusion)[i], row, 1);
                }
                CALL(DeckTable_ResetSort, self, DECK_ROW_FUSION);
            } else {
                int32_t owned = 0;
                uint32_t flags = ADDR(Trunk_CardFlags);
                do {
                    if (GAME_VAR(uint8_t, flags) != 0) {
                        owned++;
                    }
                    flags += 2;
                } while ((int32_t)flags < ADDR(Trunk_CardFlagsEnd));
                CALL(DeckTable_ReserveLists, self, DECK_ROW_TRUNK, owned);

                uint32_t card = 1;
                flags = ADDR(Trunk_CardFlags);
                do {
                    if (GAME_VAR(uint8_t, flags) != 0) {
                        uint16_t packs = CALL(CardPack_GetEntry, card);
                        uint32_t open_packs = CALL(CardPack_GetMaskUpTo);
                        if ((uint16_t)(packs & open_packs) != 0) {
                            uint32_t word = GAME_VAR(uint16_t, flags);
                            /* the copies owned less the ones in the three decks */
                            uint32_t spare = (word & 0xff) - ((word >> 12) & 3) - ((word >> 10) & 3) - ((word >> 8) & 3);
                            CALL(DeckTable_AppendTrunkEntry, self, *row, card, spare);
                        }
                    }
                    flags += 2;
                    card++;
                } while ((int32_t)flags < ADDR(Trunk_CardFlagsEnd));

                if ((uint8_t)sort_trunk) {
                    CALL(DeckTable_SortListSimple, self, *row, 7, 1, 0);
                    CALL(DeckTable_FilterList, self, DECK_ROW_TRUNK, 0xffffffff);
                    CALL(DeckTable_SortList, self, DECK_ROW_TRUNK, 1, 0, 0xffffffff, 0xffffffff, 0xffffffff, 0);
                }

                /* a tile for each of the first ten cards shown, then empty ones up to ten */
                {
                    int32_t i = 0;
                    uint32_t offset = 0;
                    for (;;) {
                        int32_t at = *row;
                        int32_t first = (int32_t)self->shown[at].first;
                        int32_t last = (int32_t)self->shown[at].last;
                        int32_t limit;
                        if (first != 0 && (int32_t)(((uint32_t)last - (uint32_t)first) & 0xfffffff0) > 0xa0) {
                            limit = 10;
                        } else if (first == 0) {
                            limit = 0;
                        } else {
                            limit = (int32_t)((uint32_t)last - (uint32_t)first) >> 4;
                        }
                        if (i >= limit) {
                            break;
                        }
                        uint32_t shown = (uint32_t)self->shown[at].first;
                        uint32_t holder = FIELD(uint32_t, shown, offset + 4);
                        uint32_t card = FIELD(uint32_t, holder, 0);
                        CALL(DeckTable_AddTile, self, card, row, 0);
                        i++;
                        offset += sizeof(SharedRef);
                    }
                }
                for (int32_t i = 0;; i++) {
                    int32_t at = *row;
                    int32_t first = (int32_t)self->shown[at].first;
                    int32_t last = (int32_t)self->shown[at].last;
                    int32_t size = first == 0 ? 0 : (int32_t)((uint32_t)last - (uint32_t)first) >> 4;
                    int32_t blanks = 0;
                    if ((int32_t)(10u - (uint32_t)size) > 0) {
                        blanks = first == 0 ? 10 : 10 - ((int32_t)((uint32_t)last - (uint32_t)first) >> 4);
                    }
                    if (i >= blanks) {
                        break;
                    }
                    CALL(DeckTable_AddTile, self, 0, row, 0);
                }

                CALL(DeckTable_LayoutRow, self, *row);
            }

            if (*row == DECK_ROW_TRUNK) {
                /* the trunk's type-ahead searches the sorted list */
                TypeAhead *search = &self->type_ahead[DECK_ROW_TRUNK];
                uint32_t length, text, room;
                search->cards = &self->shown[DECK_ROW_TRUNK];
                search->unknown_00 = 0;
                length = DeckTable_BlankLength();
                *length_slot = length;
                if (length > 0xfffffffd) {
                    CALL(String_ThrowLengthError);
                }

                text = (uint32_t)search->typed.text;
                if (text != 0) {
                    uint8_t users = *((uint8_t *)text - 1);
                    if (users != 0 && users != 0xff) {
                        if (length != 0) {
                            goto trunk_grow;
                        }
                        *((uint8_t *)text - 1) = users - 1;
                        CALL(String_Tidy, &search->typed, 0);
                        search->unknown_14 = 1;
                        goto next;
                    }
                }
                if (length == 0) {
                    CALL(String_Tidy, &search->typed, 1);
                    search->unknown_14 = 1;
                    goto next;
                }
                room = search->typed.room;
                if (room > 0x1f || room < length) {
                    CALL(String_Tidy, &search->typed, 1);
                } else {
                    goto trunk_copy;
                }
            trunk_grow:
                CALL(String_Grow, &search->typed, length);
            trunk_copy:
                {
                    uint8_t *out = (uint8_t *)FIELD(uint32_t, b, 0x950);
                    uint32_t count = *length_slot;
                    const uint8_t *source = (const uint8_t *)ADDR(String_Blank);
                    for (uint32_t i = 0; i < count; i++) {
                        out[i] = source[i];
                    }
                    out = (uint8_t *)FIELD(uint32_t, b, 0x950);
                    search->typed.length = count;
                    out[count] = 0;
                    search->unknown_14 = 1;
                }
            } else {
                goto other_row;
            }
            goto next;

        other_row:
            /* any other row's type-ahead searches the row itself */
            {
                int32_t at = *row;
                TypeAhead *search = &self->type_ahead[at];
                uint32_t search_offset = (uint32_t)at * sizeof(TypeAhead) + 0x8f4;
                uint32_t typed = (uint32_t)&search->typed;
                uint32_t length, text, room;

                *search_slot = (uint32_t)search;
                search->cards = &self->rows[at];
                search->unknown_00 = 0;

                length = DeckTable_BlankLength();
                *length_slot = length;
                if (length > 0xfffffffd) {
                    CALL(String_ThrowLengthError);
                }

                text = FIELD(uint32_t, b, search_offset + 8);
                if (text != 0) {
                    uint8_t users = *((uint8_t *)text - 1);
                    if (users != 0 && users != 0xff) {
                        if (length != 0) {
                            goto grow;
                        }
                        *((uint8_t *)text - 1) = users - 1;
                        FIELD(uint32_t, b, search_offset + 8) = 0;
                        FIELD(uint32_t, b, search_offset + 0xc) = 0;
                        FIELD(uint32_t, b, search_offset + 0x10) = 0;
                        goto assigned;
                    }
                }
                if (length == 0) {
                    CALL(String_Tidy, typed, 1);
                    goto assigned;
                }
                room = FIELD(uint32_t, b, search_offset + 0x10);
                if (room > 0x1f || room < length) {
                    CALL(String_Tidy, typed, 1);
                } else {
                    goto copy;
                }
            grow:
                CALL(String_Grow, typed, length);
            copy:
                {
                    uint8_t *out = (uint8_t *)FIELD(uint32_t, b, search_offset + 8);
                    uint32_t count = *length_slot;
                    const uint8_t *source = (const uint8_t *)ADDR(String_Blank);
                    for (uint32_t i = 0; i < count; i++) {
                        out[i] = source[i];
                    }
                    out = (uint8_t *)FIELD(uint32_t, b, search_offset + 8);
                    FIELD(uint32_t, b, search_offset + 0xc) = count;
                    out[count] = 0;
                }
            assigned:
                FIELD(uint32_t, b, search_offset + 0x14) = 0;
            }

        next:
            *row = *row + 1;
        } while (*row < *rows);
    }

    for (int32_t i = 0; i < 3; i++) {
        CALL(DeckTable_ArrangeRow, self, i, 1, 0);
    }
}
