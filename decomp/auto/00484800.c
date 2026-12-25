#include "../decomp.h"

/* calls a base initializer/destructor on this, optionally frees it, returns this */
GAME_FN(0x484800, THISCALL, uint32_t, MovieScreen_Delete, (uint32_t *self, uint32_t flags)) {
    CALL(MovieScreen_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return (uint32_t)self;
}
