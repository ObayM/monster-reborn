#include "../decomp.h"

/* destroying destructor: runs base cleanup, optionally frees the object, returns this */
GAME_FN(0x442840, THISCALL, uint32_t, sub_442840, (void *self, uint32_t flags)) {
    CALL_THIS(0x442860, self);
    if (flags & 1) {
        CALL_CDECL(0x54a2d0, self);
    }
    return (uint32_t)self;
}
