#include "../types/mouse.h"

/* installs the vtable at Mouse_Vtable, then runs the base initializer on this */
GAME_FN(0x54ae10, THISCALL, uint32_t, Mouse_Destruct, (Mouse *self)) {
    self->vtbl = ADDR(Mouse_Vtable);
    return CALL(WindowHandlers_RemoveForCurrentThread, self);
}
