#include "../types/picture.h"

/* sets the object's vtable pointer, then tail-calls the base initializer at Picture_Release */
GAME_FN(0x5462f0, THISCALL, uint32_t, Picture_Destruct, (Picture *self)) {
    self->vtbl = ADDR(Picture_Vtable);
    return CALL(Picture_Release, self);
}
