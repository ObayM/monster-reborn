#include "../types/std.h"

/* sets this object's vtable and, if the low bit of the flag is set, frees the object */
GAME_FN(0x40c2d0, THISCALL, uint32_t, SharedRef_DeleteBase, (void *self, uint32_t flags)) {
    ((SharedRef *)self)->vtbl = ADDR(BaseRef_Vtable);
    if ((uint8_t)flags & 1) {
        CALL(Mem_Free, self);
    }
    return (uint32_t)self;
}
