#include "../types/pace.h"

/* the configured rate */
GAME_FN(0x545720, THISCALL, uint32_t, Pace_GetRate, (Pace *self)) {
    return self->rate;
}
