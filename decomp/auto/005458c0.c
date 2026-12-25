#include "../types/pace.h"

/* estimates frames a second from the tick counts of the recent frames */
GAME_FN(0x5458c0, THISCALL, uint32_t, Pace_EstimateFps, (Pace *self)) {
    uint32_t sample = self->sample;
    if (sample < 16) {
        return 0;
    }
    if (sample < 32) {
        /* 15 frames apart */
        uint32_t diff = self->at[sample - 1] - self->at[sample - 16];
        if (diff == 0) {
            return 0;
        }
        return ((diff >> 1) + 15000) / diff;
    }
    /* 31 frames apart */
    uint32_t diff = self->at[(sample - 1) & 31] - self->at[sample & 31];
    if (diff == 0) {
        return 0;
    }
    return ((diff >> 1) + 31000) / diff;
}
