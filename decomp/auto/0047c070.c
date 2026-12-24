#include "../decomp.h"

/* destructor-style function: runs cleanup, optionally frees the object, returns this */
GAME_FN(0x47c070, THISCALL, uint32_t, Destruct_47c070, (void *self, uint32_t flags)) {
    CALL_THIS(0x47c090, self);
    if (flags & 1) {
        CALL_CDECL(0x54a2d0, self);
    }
    return (uint32_t)self;
}
