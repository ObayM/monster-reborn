#include "../decomp.h"

/* scalar deleting destructor: resets the vtable, optionally frees the object, returns this */
GAME_FN(0x40f260, THISCALL, void *, Rand_Delete, (void *self, uint32_t flags)) {
    CALL(Rand_DestructBase, self);
    if ((flags & 1) != 0) {
        CALL(Mem_Free, self);
    }
    return self;
}
