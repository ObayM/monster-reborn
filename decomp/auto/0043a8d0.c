#include "../decomp.h"

/* deleting destructor: runs the destructor body, then frees the object when the delete flag is set */
GAME_FN(0x43a8d0, THISCALL, uint32_t, Class_Delete_43a8d0, (void *self, uint32_t flags)) {
    CALL_THIS(0x43a7b0, self);
    if ((flags & 1) != 0) {
        CALL_CDECL(0x54a2d0, self);
    }
    return (uint32_t)self;
}
