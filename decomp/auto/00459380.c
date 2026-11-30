#include "../decomp.h"

/* scalar deleting destructor: runs the base destructor, then frees the object if flag bit 0 is set */
GAME_FN(0x459380, THISCALL, uint32_t, Obj_ScalarDelete_459380, (uint32_t self, uint32_t flags)) {
    CALL_THIS(0x47b8c0, self);
    if (flags & 1) {
        CALL_CDECL(0x54a2d0, self);
    }
    return self;
}
