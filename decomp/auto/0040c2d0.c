#include "../decomp.h"

/* sets this object's vtable and, if the low bit of the flag is set, frees the object */
GAME_FN(0x40c2d0, THISCALL, uint32_t, SharedRef_DeleteBase, (void *self, uint32_t flags)) {
    FIELD(uint32_t, self, 0x0) = ADDR(SharedRef_BaseVtable);
    if ((flags & 0xff) & 1) {
        CALL(Mem_Free, self);
    }
    return (uint32_t)self;
}
