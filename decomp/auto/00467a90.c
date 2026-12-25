#include "../types/deck_table.h"

/* moves the keyboard to the previous area, wrapping around and skipping closed ones */
GAME_FN(0x467a90, THISCALL, void, DeckTable_PrevArea, (DeckTable *self)) {
    int32_t area = self->cursor_area;
    self->cursor_area = area - 1;
    if (area == 0) {
        self->cursor_area = 4;
    }
    if (self->mode == 1 && self->cursor_area == 0) {
        self->cursor_area = 1;
    }
    if (TrunkPanel_SlideX == 0 && self->cursor_area == 4) {
        self->cursor_area = 3;
    }
}
