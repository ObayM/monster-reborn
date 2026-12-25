#include "../types/screen_effect.h"

/* advances the timer; busy while it is below 0x140, and the timer's high bytes with the busy flag in the low byte */
GAME_FN(0x4500e0, THISCALL, uint32_t, SpSummonEffect_Update, (SpSummonEffect *self)) {
    self->effect.time += 8;
    self->effect.busy = self->effect.time <= 0x140;
    return (uint32_t)(self->effect.time & 0xffffff00) | self->effect.busy;
}
