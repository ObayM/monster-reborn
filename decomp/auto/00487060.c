#include "../types/place_marks.h"

/* advances the animation timer, stopping it while the mark is held */
GAME_FN(0x487060, THISCALL, uint32_t, TributeMark_Update, (TributeMark *self)) {
    int32_t time = self->time;
    if (self->released || time < 0x80) time += 8;
    self->time = time;
    self->object.active = time <= 0x180;
    if (time == 0x88) return CALL(Sound_Play, 0x1000000c, 0);
    return time;
}
