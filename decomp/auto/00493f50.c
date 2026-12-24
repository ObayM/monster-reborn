#include "../decomp.h"

/* destructor-thunk: runs the destructor and frees the object when the delete flag is set */
GAME_FN(0x493f50, THISCALL, uint32_t, sub_493f50, (uint32_t *self, uint32_t flags)) {
    CALL_THIS(0x493f70, self);
    if (flags & 1) {
        CALL_CDECL(0x54a2d0, self);
    }
    return (uint32_t)self;
}
