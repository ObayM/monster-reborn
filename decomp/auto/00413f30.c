#include "../decomp.h"

/* scalar deleting destructor: runs destructor and frees the object if the flag bit is set */
GAME_FN(0x413f30, THISCALL, uint32_t, sub_413f30, (uint32_t *self, uint32_t flags)) {
    CALL_THIS(0x413f50, self);
    if (flags & 1) {
        CALL_CDECL(0x54a2d0, self);
    }
    return (uint32_t)self;
}
