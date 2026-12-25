#include "../decomp.h"

/* destructor: restores the base vtable and unregisters the window message handler */
GAME_FN(0x4102f0, THISCALL, uint32_t, Keyboard_Destruct, (void *self)) {
    *(uint32_t *)self = ADDR(Keyboard_Vtable);
    return CALL(WindowHandlers_RemoveForCurrentThread, (uint32_t)self);
}
