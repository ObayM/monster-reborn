#include "../decomp.h"

/* installs the vtable at Mouse_Vtable, then runs the base initializer on this */
GAME_FN(0x54ae10, THISCALL, uint32_t, Mouse_Destruct, (uint32_t *self)) {
    *self = ADDR(Mouse_Vtable);
    return CALL(WindowHandlers_RemoveForCurrentThread, self);
}
