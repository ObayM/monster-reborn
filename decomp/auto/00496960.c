#include "../decomp.h"

/* sets the object's vtable, optionally frees this object, and returns it */
GAME_FN(0x496960, THISCALL, uint32_t *, Drawable_Delete, (uint32_t *self, uint32_t flags)) {
    *(uint32_t *)self = STR(0x5dc534, "`iI");
    if (flags & 1) {
        CALL(Mem_Free, (uint32_t)self);
    }
    return self;
}
