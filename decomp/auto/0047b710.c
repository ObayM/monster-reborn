#include "../decomp.h"

/* scalar deleting destructor: runs the destructor, frees the object if flag bit 0 is set */
GAME_FN(0x47b710, THISCALL, uint32_t, Obj_ScalarDeletingDtor_47b710, (uint32_t self, uint32_t flags)) {
    CALL_THIS(0x47b730, self);
    if (flags & 1) {
        CALL_CDECL(0x54a2d0, self);
    }
    return self;
}
