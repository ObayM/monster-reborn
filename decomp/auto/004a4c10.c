#include "../decomp.h"

/* sets the vtable pointer and tail-calls the base constructor */
GAME_FN(0x4a4c10, THISCALL, uint32_t, Dib_Destruct, (uint32_t *self)) {
    self[0] = ADDR(Dib_Vtable);
    return CALL(Dib_Release, self);
}
