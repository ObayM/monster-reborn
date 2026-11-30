#include "../decomp.h"

/* scalar deleting destructor: runs the destructor, frees the object if bit 0 of flags is set */
GAME_FN(0x4a9d90, THISCALL, uint32_t, Obj_ScalarDeletingDtor_4a9d90, (uint32_t self, uint32_t flags)) {
    CALL_THIS(0x4a9db0, self);
    if (flags & 1) {
        CALL_CDECL(0x54a2d0, self);
    }
    return self;
}
