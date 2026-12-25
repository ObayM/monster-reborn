#include "../types/pace.h"

/* keeps the frame rate: sleeps until the next frame is due (0 frames a second: no limit) and counts the late ones */
GAME_FN(0x545780, THISCALL, void, Pace_Wait, (Pace *self))
{
    uint32_t now = CALL_STD(GAME_VAR(uint32_t, Timer_UsesWinmm ? IMP_timeGetTime : IMP_GetTickCount));
    if (self->rate && self->frames % self->rate == 0) {
        self->late_before = self->lates;
        self->lates = 0;
    }
    self->at[self->sample & 31] = now;
    if (++self->sample == 64) self->sample = 32;
    self->frames++;
    if (!self->rate) {
        self->waited[self->sample & 31] = 0;
        return;
    }
    self->part = (self->part & 0xffff) + self->period;
    uint32_t due = self->part >> 16;
    uint32_t passed = now - self->last;
    if (passed < due) {
        self->slept += passed;
        self->waited[self->sample & 31] = passed;
        self->late = 0;
        WIN32(Sleep, due - passed);
        self->last += due;
        return;
    }
    uint32_t over = passed - due;
    if (over >= 250) over = 0;
    self->late = over >= due * 3;
    if (self->late) self->lates++;
    self->last = now - over;
    self->waited[self->sample & 31] = 0;
}
