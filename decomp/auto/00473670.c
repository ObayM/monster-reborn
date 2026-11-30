#include "../decomp.h"

/* scalar deleting destructor: runs the destructor, frees the object if flag bit 0 is set */
GAME_FN(0x473670, THISCALL, uint32_t, Obj_ScalarDeletingDtor_473670, (uint32_t self, uint32_t flags)) {
    CALL_THIS(0x473690, self);
    if (flags & 1) {
        CALL_CDECL(0x54a2d0, self);
    }
    return self;
}
