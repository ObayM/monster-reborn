#include "../decomp.h"

/* destructor: back to the base vtable, then release the handle */
GAME_FN(0x54d450, THISCALL, uint32_t, Mutex_Destruct, (uint32_t *self)) {
    *self = ADDR(Mutex_Vtable);
    return CALL(Mutex_Release, self);
}
