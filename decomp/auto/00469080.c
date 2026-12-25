#include "../types/deck_table.h"

/* one entry of a row table: the card number sits at +4 */
typedef struct CursorRowEntry {
    uint8_t  pad00[4];
    uint32_t card;         /* 0x04 */
    uint8_t  pad08[8];
} CursorRowEntry;
_Static_assert(sizeof(CursorRowEntry) == 0x10, "CursorRowEntry");

/* one 0x10-stride slot per deck row, pointing at that row's entry table */
typedef struct CursorRowSlot {
    CursorRowEntry *entries; /* 0x00 */
    uint8_t  pad04[0x0c];
} CursorRowSlot;
_Static_assert(sizeof(CursorRowSlot) == 0x10, "CursorRowSlot");

typedef struct Unk469080 {
    uint8_t  pad00[4];
    uint32_t mode;         /* 0x04  1: take the row the cursor is on, 2: always the trunk */
    uint8_t  pad08[4];
    uint32_t index;        /* 0x0c  entry in the row's table */
    uint32_t trunk_index;  /* 0x10  entry in the trunk's table */
    uint8_t  pad14[8];
    int32_t  row;          /* 0x1c  the row the cursor is on */
    uint8_t  pad20[4];
    CursorRowSlot rows[4]; /* 0x24  main, side, fusion and trunk */
} Unk469080;
_Static_assert(offsetof(Unk469080, mode) == 0x04 && offsetof(Unk469080, index) == 0x0c &&
               offsetof(Unk469080, trunk_index) == 0x10 && offsetof(Unk469080, row) == 0x1c &&
               offsetof(Unk469080, rows) == 0x24, "Unk469080");

/* the card number under the cursor, reporting the row and the entry in it */
GAME_FN(0x469080, THISCALL, uint32_t, DeckTable_GetCursorCard,
        (Unk469080 *self, uint32_t *out_row, uint32_t *out_index)) {
    int32_t row = self->row;
    if (row < 0)
        return 0;
    uint32_t mode = self->mode;
    if (mode == 1) {
        *out_row = (uint32_t)row;
        uint32_t index = self->index;
        *out_index = index;
        return self->rows[row].entries[index].card;
    }
    if (mode == 2) {
        *out_row = DECK_ROW_TRUNK;
        uint32_t index = self->trunk_index;
        *out_index = index;
        return self->rows[DECK_ROW_TRUNK].entries[index].card;
    }
    return 0;
}
