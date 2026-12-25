#include "../types/pad.h"

/* constructor: sets the device vtable and clears current and both halves of down */
GAME_FN(0x547780, THISCALL, Buttons *, PadDevice_Construct, (Buttons *self)) {
    uint32_t *down = (uint32_t *)self->down;
    self->vtbl = ADDR(PadDevice_Vtable);
    self->current = 0;
    for (int i = 0; i < 0x80; i++) {
        down[i] = 0;
    }
    return self;
}
