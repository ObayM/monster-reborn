#include "../decomp.h"

/* scalar deleting destructor: runs the destructor, frees the object if the delete flag is set */
GAME_FN(0x4a5ff0, THISCALL, uint32_t, Array_DeletingDtor_4a5ff0, (uint32_t *self, uint32_t flags)) {
    CALL_THIS(0x4a6010, self);
    if (flags & 1) {
        CALL_CDECL(0x54a2d0, self);
    }
    return (uint32_t)self;
}
