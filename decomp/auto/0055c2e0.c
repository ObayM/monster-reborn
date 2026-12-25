#include "../types/transition.h"

/* constructor: sets the vtable, gives the slide a default range and clears its flags */
GAME_FN(0x55c2e0, THISCALL, uint32_t, Slide_Construct, (Slide *self)) {
    self->vtbl = ADDR(Slide_Vtable);
    CALL(Slide_SetRange, self, 0, 0x7fffffff, 1);
    self->use_start = 0;
    self->unknown_1a = 0;
    CALL(Slide_Reset, self);
    return (uint32_t)self;
}
