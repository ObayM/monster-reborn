#include "../decomp.h"

/* scalar deleting destructor: run cleanup, optionally free the object, return this */
GAME_FN(0x40fcf0, THISCALL, uint32_t, ObjectList_Delete, (void *self, uint32_t flags)) {
    CALL(ObjectList_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return (uint32_t)self;
}
