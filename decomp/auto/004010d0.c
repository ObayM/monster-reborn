#include "../decomp.h"

/* destructor helper: runs cleanup, optionally frees the object, returns this */
GAME_FN(0x4010d0, THISCALL, uint32_t, Session_Delete, (uint32_t *self, uint32_t flags)) {
    CALL(Session_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return (uint32_t)self;
}
