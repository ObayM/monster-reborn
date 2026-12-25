#include "../decomp.h"

/* resets the object's vtable pointer and calls the base cleanup routine */
GAME_FN(0x4102f0, THISCALL, uint32_t, Keyboard_Destruct, (void *self)) {
    *(uint32_t *)self = ADDR(Keyboard_Vtable);
    return CALL(WindowHandlers_RemoveForCurrentThread, (uint32_t)self);
}
