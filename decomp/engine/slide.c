/* Value sliding toward an end each frame */
#include "../types/transition.h"

GAME_DELETE(0x547560, Slide_Delete, Slide_Destruct)
GAME_EMPTY_INIT(0x55c250, Slide_StaticInit1)
GAME_EMPTY_INIT(0x55c280, Slide_StaticInit2)

/* marks the one-time setup flag and registers the empty exit callback */
GAME_FN(0x55C2B0, THISCALL, uint32_t, Slide_StaticInit3, (uint32_t self)) {
    uint8_t flags = StaticInit_Guard;
    if ((flags & 1) == 0) {
        StaticInit_Guard = (uint8_t)(flags | 1);
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}

/* constructor: sets the vtable, gives the slide a default range and clears its flags */
GAME_FN(0x55c2e0, THISCALL, uint32_t, Slide_Construct, (Slide *self)) {
    self->vtbl = ADDR(Slide_Vtable);
    CALL(Slide_SetRange, self, 0, 0x7fffffff, 1);
    self->use_start = 0;
    self->unknown_1a = 0;
    CALL(Slide_Reset, self);
    return (uint32_t)self;
}

/* sets the vtable pointer of an object under construction */
GAME_FN(0x55c310, THISCALL, void, Slide_Destruct, (void **self)) {
    *self = (void *)ADDR(Slide_Vtable);
}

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

/* sets the range the value moves in and how far it goes per frame */
GAME_FN(0x55c350, THISCALL, void, Slide_SetRange, (Slide *self, uint32_t from, uint32_t to, uint32_t step)) {
    self->step = step;
    self->from = from;
    self->to = to;
}

/* moves the value towards its end by the step each frame, or one step every so many frames if that is negative */
GAME_FN(0x55c370, THISCALL, void, Slide_Update, (Slide *self))
{
    int32_t step = self->step;
    uint8_t down = self->reverse;
    int32_t end = down ? self->from : self->to;
    if (step <= 0) {
        if (++self->waited != -step) return;
        self->waited = 0;
        step = 1;
    }
    int32_t pos = self->value + (down ? -step : step);
    int32_t done = down ? pos <= end : pos >= end;
    self->value = done ? end : pos;
    self->done = done;
}

GAME_EMPTY_INIT(0x55c410, Slide_StaticInit4)
