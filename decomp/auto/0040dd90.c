#include "../decomp.h"

/* scalar deleting destructor: runs the destructor, frees the object if bit 0 of flags is set */
GAME_FN(0x40dd90, THISCALL, uint32_t, Obj_DeletingDtor_40dd90, (uint32_t self, uint32_t flags)) {
    CALL_THIS(0x40ddb0, self);
    if ((flags & 1) != 0) {
        CALL_CDECL(0x54a2d0, self);
    }
    return self;
}
