#include "../decomp.h"

/* scalar deleting destructor: runs destructor, optionally frees object, returns this */
GAME_FN(0x4615b0, THISCALL, uint32_t, ScalarDeletingDestructor_4615b0, (uint32_t self, uint32_t flags)) {
    CALL_THIS(0x448700, self);
    if ((flags & 1) != 0) {
        CALL_CDECL(0x54a2d0, self);
    }
    return self;
}
