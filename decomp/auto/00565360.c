#include "../decomp.h"

/* scalar deleting destructor: runs the destructor and conditionally frees the object */
GAME_FN(0x565360, THISCALL, uint32_t *, ScalarDeletingDtor_565360, (uint32_t *self, uint32_t flags)) {
    CALL_THIS(0x565380, self);
    if ((flags & 1) != 0) {
        CALL_CDECL(0x54a2d0, self);
    }
    return self;
}
