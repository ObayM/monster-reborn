#include "../types/deck_table.h"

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
