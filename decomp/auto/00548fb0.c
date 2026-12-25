#include "../types/pad.h"

/* Restores the base vtable. */
GAME_FN(0x548fb0, THISCALL, void, Buttons_Destruct, (Buttons *self)) {
    self->vtbl = ADDR(Buttons_Vtable);
}
