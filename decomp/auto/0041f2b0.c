#include "../decomp.h"

/* scalar deleting destructor: runs the destructor, then frees the object if bit 0 of flags is set */
GAME_FN(0x41f2b0, THISCALL, uint32_t, Obj_DeletingDtor_41f2b0, (uint32_t self, uint32_t flags)) {
    CALL_THIS(0x41f2d0, self);
    if (flags & 1) {
        CALL_CDECL(0x54a2d0, self);
    }
    return self;
}
