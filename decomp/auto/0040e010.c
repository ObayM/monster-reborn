#include "../types/affect_marks.h"

/* scrolls the strips, starting over whenever the pointer moves to another card */
GAME_FN(0x40e010, THISCALL, void, AffectMarks_Update, (AffectMarks *self)) {
    self->phase = (self->phase + 8) & 0xff;
    uint32_t card_view = Cursor_CardObject;
    if (card_view != 0 && self->card_view != card_view) {
        self->phase = 0;
    }
    self->card_view = card_view;
}
