#include "../types/screen.h"

/* base screen constructor */
GAME_FN(0x4847e0, THISCALL, void *, Screen_Construct, (Screen *self)) {
    self->unknown_08 = 0;
    self->game = 0;
    self->vtbl = ADDR(Screen_Vtable);
    return self;
}
