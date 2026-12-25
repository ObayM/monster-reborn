#include "../types/place_marks.h"

/* Speeds the timer up to 8 per frame once the mark is released or past 0x80, and keeps it active until 0x180. */
GAME_FN(0x4877b0, THISCALL, int32_t, FusionMark_Update, (FusionMark *self)) {
    int32_t step = (self->released || self->time < 0x80) ? 8 : 0;
    self->time += step;
    self->object.active = self->time < 0x180;
    return self->time;
}
