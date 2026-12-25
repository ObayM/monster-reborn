#include "../types/dib.h"

/* sets the vtable pointer and tail-calls the base destructor */
GAME_FN(0x4a4c10, THISCALL, uint32_t, Dib_Destruct, (Dib *self)) {
    self->vtbl = ADDR(Dib_Vtable);
    return CALL(Dib_Release, self);
}
