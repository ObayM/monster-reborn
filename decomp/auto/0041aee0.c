#include "../decomp.h"

/* constructor: set vtable and optionally free the object */
GAME_FN(0x41aee0, THISCALL, uint32_t, TextLayoutRef_DeleteBase, (void *self, uint8_t flags)) {
    FIELD(uint32_t, self, 0x0) = ADDR(TextLayoutRef_BaseVtable);
    if ((flags & 1) != 0) {
        CALL(Mem_Free, self);
    }
    return (uint32_t)self;
}
