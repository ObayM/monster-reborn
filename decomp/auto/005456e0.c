#include "../types/pace.h"

/* resets state, sets the rate and derives the period: a second in 16.16 fixed point */
GAME_FN(0x5456e0, THISCALL, void, Pace_Init, (Pace *self, uint32_t rate)) {
    CALL(Pace_Reset, self);
    CALL(Pace_ClearSlept, self);
    self->frames = 0;
    self->unknown_14 = 0;
    self->sample = 0;
    self->rate = rate;
    if (rate != 0) {
        self->part = 0;
        self->period = 0x3e80000 / rate;
    }
}
