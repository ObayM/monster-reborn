#include "../decomp.h"

/* scalar deleting destructor: runs the destructor, then frees the object if flag bit 0 is set */
GAME_FN(0x414bb0, THISCALL, uint32_t, ScalarDeletingDestructor_414bb0, (uint32_t self, uint32_t flags)) {
    CALL_THIS(0x414bd0, self);
    if (flags & 1) {
        CALL_CDECL(0x54a2d0, self);
    }
    return self;
}
