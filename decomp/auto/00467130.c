#include "../types/deck_table.h"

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
