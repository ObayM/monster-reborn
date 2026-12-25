#include "../types/card_view.h"

/* Returns the index that place numbers 1 to 4 and 6 to 9 were folded into. */
GAME_FN(0x4189d0, THISCALL, uint32_t, CardView_MoveTo, (CardView *self, uint16_t *src)) {
    self->from_x = self->x;
    self->from_y = self->y;
    self->old_spot.word = self->spot.word;
    self->target_fixed = 0;
    uint16_t word = *src;
    self->move_progress = 0;
    self->spot.word = word;
    uint32_t place = (word >> 1) & 0x1f;
    if (place >= 1 && place <= 4) {
        self->spot.word = (uint16_t)(((place % 5) & 0xff) << 6 | (word & 0xc001));
        return place / 5;
    }
    if (place >= 6 && place <= 9) {
        self->spot.word = (uint16_t)((((place % 5) & 0xff) << 6) | (word & 0xc00b) | 0xa);
        return place / 5;
    }
    return place;
}
