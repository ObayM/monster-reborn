#include "../decomp.h"

/* destroying destructor: runs base cleanup, optionally frees the object, returns this */
GAME_FN(0x442840, THISCALL, uint32_t, AttributeDialog_Delete, (void *self, uint32_t flags)) {
    CALL(AttributeDialog_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return (uint32_t)self;
}
