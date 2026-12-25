#include "../decomp.h"

/* destructor-style cleanup wrapper, optionally frees the object */
GAME_FN(0x40fed0, THISCALL, uint32_t, Pointer_Delete, (uint32_t self, uint32_t flags)) {
    CALL(Pointer_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}
