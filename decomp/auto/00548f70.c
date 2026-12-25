#include "../types/pad.h"

/* Constructor: sets the vtable and clears the current half and both button buffers. */
GAME_FN(0x548f70, THISCALL, Buttons *, Buttons_Construct, (Buttons *self)) {
    uint32_t *word = (uint32_t *)self->down;

    self->vtbl = ADDR(Buttons_Vtable);
    self->current = 0;
    for (uint32_t i = 0; i < 128; i++) {
        word[i] = 0;
    }
    return self;
}
