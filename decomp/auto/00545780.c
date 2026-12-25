#include "../decomp.h"

/* keeps the frame rate: sleeps until the next frame is due (0 frames a second: no limit) and counts the late ones */
struct pace { uint32_t rate, period, last, part, slept, unused; uint32_t at[32], waited[32]; uint32_t n, frames; uint8_t late; uint32_t late_before, lates; };
GAME_FN(0x545780, THISCALL, void, Wait_545780, (struct pace *self))
{
    uint32_t now = CALL_STD(GAME_VAR(uint32_t, GAME_VAR(uint8_t, Timer_UsesWinmm) ? 0x5da330 : 0x5da1e8));
    if (self->rate && self->frames % self->rate == 0) { self->late_before = self->lates; self->lates = 0; }
    self->at[self->n & 31] = now;
    if (++self->n == 64) self->n = 32;
    self->frames++;
    if (!self->rate) { self->waited[self->n & 31] = 0; return; }
    self->part = (self->part & 0xffff) + self->period;
    uint32_t due = self->part >> 16, passed = now - self->last;
    if (passed < due) {
        self->slept += passed;
        self->waited[self->n & 31] = passed;
        self->late = 0;
        CALL_STD(GAME_VAR(uint32_t, 0x5da1ec), due - passed);
        self->last += due;
        return;
    }
    uint32_t over = passed - due;
    if (over >= 250) over = 0;
    self->late = over >= due * 3;
    if (self->late) self->lates++;
    self->last = now - over;
    self->waited[self->n & 31] = 0;
}
