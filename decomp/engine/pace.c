/* Frame pacing timer */
#include "../types/pace.h"

GAME_EMPTY_INIT(0x545670, Pace_StaticInit1)
GAME_EMPTY_INIT(0x5456a0, Pace_StaticInit2)

/* Starts at 60 updates a second. */
GAME_FN(0x5456d0, THISCALL, uint32_t, Pace_Construct, (uint32_t self)) {
    CALL(Pace_Init, self, 60);
    return self;
}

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

/* the configured rate */
GAME_FN(0x545720, THISCALL, uint32_t, Pace_GetRate, (Pace *self)) {
    return self->rate;
}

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

/* forgets how long the last frames slept */
GAME_FN(0x545770, THISCALL, void, Pace_ClearSlept, (Pace *self)) {
    self->slept = 0;
}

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

GAME_EMPTY_INIT(0x545920, Pace_StaticInit3)
