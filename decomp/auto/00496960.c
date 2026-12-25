#include "../decomp.h"

/* sets the object's vtable, optionally frees this object, and returns it */
GAME_FN(0x496960, THISCALL, uint32_t *, Drawable_Delete, (uint32_t *self, uint32_t flags)) {
    *self = ADDR(Drawable_Vtable);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}
