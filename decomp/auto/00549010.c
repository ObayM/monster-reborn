#include "../types/frame_hook.h"

/* constructor: installs vtable Hook_Vtable, zeroes two fields, sets a flag byte */
GAME_FN(0x549010, THISCALL, Hook *, Hook_Construct, (Hook *self)) {
    self->vtbl = ADDR(Hook_Vtable);
    self->unknown_04 = 0;
    self->unknown_08 = 0;
    self->enabled = 1;
    return self;
}
