#include "../types/deck_table.h"

/* moves the keyboard to the next area, wrapping to the first one in places it must not reach */
GAME_FN(0x467a50, THISCALL, void, DeckTable_NextArea, (DeckTable *self)) {
    int32_t area = (self->cursor_area + 1) % 5;
    self->cursor_area = area;
    if ((self->mode == 1 && area == 2) || (TrunkPanel_SlideX == 0 && area == 4)) {
        self->cursor_area = 0;
    }
}
