#include "../types/transition.h"

/* moves the value towards its end by the step each frame, or one step every so many frames if that is negative */
GAME_FN(0x55c370, THISCALL, void, Slide_Update, (Slide *self))
{
    int32_t step = self->step;
    uint8_t down = self->reverse;
    int32_t end = down ? self->from : self->to;
    if (step <= 0) {
        if (++self->waited != -step) return;
        self->waited = 0;
        step = 1;
    }
    int32_t pos = self->value + (down ? -step : step);
    int32_t done = down ? pos <= end : pos >= end;
    self->value = done ? end : pos;
    self->done = done;
}
