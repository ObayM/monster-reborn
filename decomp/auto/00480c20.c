#include "../types/phase_buttons.h"

/* moves the banner's animation timer along, according to what it shows */
GAME_FN(0x480c20, THISCALL, uint32_t, PhaseName_Update, (PhaseName *self)) {
    int32_t phase = self->phase;
    if (phase == -1) return phase;
    if (phase != 3) {
        self->time += 8;
        return phase;
    }
    int32_t time = self->time;
    if (time >= 0x40 && time < 0x80) {
        self->time = time + 4;
        return time + 4;
    }
    self->time = time + 8;
    return time;
}
