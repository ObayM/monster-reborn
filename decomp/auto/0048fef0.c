#include "../decomp.h"

/* scalar deleting destructor: runs destructor, optionally frees the object */
GAME_FN(0x48fef0, THISCALL, uint32_t, ScalarDeletingDtor_48fef0, (uint32_t self, uint32_t flags)) {
    CALL_THIS(0x48ff10, self);
    if (flags & 1) {
        CALL_CDECL(0x54a2d0, self);
    }
    return self;
}
