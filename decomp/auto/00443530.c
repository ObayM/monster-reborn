#include "../decomp.h"

/* scalar deleting destructor: run the destructor body, then free the object if the delete flag bit is set */
GAME_FN(0x443530, THISCALL, uint32_t, sub_443530, (uint32_t *self, uint32_t flags)) {
    CALL_THIS(0x443550, self);
    if (flags & 1) {
        CALL_CDECL(0x54a2d0, self);
    }
    return (uint32_t)self;
}
