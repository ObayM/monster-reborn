#include "../decomp.h"

/* scalar deleting destructor: destroys the object, optionally frees it, and returns its address */
GAME_FN(0x46e170, THISCALL, uint32_t, sub_46e170, (void *self, uint32_t flags)) {
    CALL_THIS(0x46c940, self);
    if (flags & 1) {
        CALL_CDECL(0x54a2d0, self);
    }
    return (uint32_t)self;
}
