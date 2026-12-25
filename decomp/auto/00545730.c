#include "../types/pace.h"

/* records the current tick count and clears the lateness counters */
GAME_FN(0x545730, THISCALL, void, Pace_Reset, (Pace *self)) {
    uint32_t now;
    if (Timer_UsesWinmm != 0) {
        now = WIN32(timeGetTime);
    } else {
        now = WIN32(GetTickCount);
    }
    self->last = now;
    self->late = 0;
    self->late_before = 0;
    self->lates = 0;
}
