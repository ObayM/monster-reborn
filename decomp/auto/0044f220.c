#include "../decomp.h"

/* scalar deleting destructor: runs the destructor body, frees the object if flag bit 0 is set */
GAME_FN(0x44f220, THISCALL, uint32_t, Obj_ScalarDeletingDtor_44f220, (uint32_t self, uint32_t flags)) {
    CALL_THIS(0x44f240, self);
    if (flags & 1) {
        CALL_CDECL(0x54a2d0, self);
    }
    return self;
}
