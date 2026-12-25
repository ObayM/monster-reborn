#include "../decomp.h"

/* sets the vtable pointer at [this] and tail-calls the initializer at Mutex_Release */
GAME_FN(0x54d450, THISCALL, uint32_t, Mutex_Destruct, (uint32_t *this)) {
    *this = ADDR(Mutex_Vtable);
    return CALL(Mutex_Release, this);
}
