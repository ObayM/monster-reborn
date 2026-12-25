#include "../types/transition.h"

/* resets the state fields and the current value, from start if the range was set up for it */
GAME_FN(0x55c320, THISCALL, uint32_t, Slide_Reset, (Slide *self)) {
    uint8_t use_start = self->use_start;
    self->waited = 0;
    self->done = 0;
    self->unknown_19 = 0;
    self->reverse = 0;
    if (use_start == 0) {
        self->value = self->from;
        return self->value;
    }
    self->value = self->start;
    return 0;
}
