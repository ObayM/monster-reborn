#include "../decomp.h"

/* scalar deleting destructor: runs destructor, optionally frees the object */
GAME_FN(0x546d00, THISCALL, uint32_t, ScalarDeletingDestructor_546d00, (uint8_t *self, uint8_t flags)) {
    CALL_THIS(0x546ce0, self);
    if ((flags & 1) != 0) {
        CALL_CDECL(0x54a2d0, (uint32_t)self);
    }
    return (uint32_t)self;
}
