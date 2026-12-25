#include "../types/pad.h"

/* puts the device vtable back, as destructors do */
GAME_FN(0x5477c0, THISCALL, void, PadDevice_Destruct, (Buttons *self)) {
    self->vtbl = ADDR(PadDevice_Vtable);
}
