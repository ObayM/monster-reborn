#include "../types/screen_effect.h"

/* plays the sound on the first frame, then counts time up in steps of 0x10 until the effect is done */
GAME_FN(0x450590, THISCALL, uint32_t, ActivateEffect_Update, (ActivateEffect *self)) {
    if (self->effect.time == 0) {
        CALL(Sound_Play, 0x1000000d, 0);
    }
    self->effect.time += 0x10;
    self->effect.busy = self->effect.time <= 0x100;
    return (self->effect.time & 0xffffff00u) | self->effect.busy;
}
