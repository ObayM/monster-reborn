#include "../decomp.h"

/* scalar deleting destructor: runs destructor, frees object if flag bit 0 set */
GAME_FN(0x441470, THISCALL, uint32_t, Obj_ScalarDeletingDtor_441470, (uint32_t self, uint32_t flags)) {
    CALL_THIS(0x441490, self);
    if (flags & 1) {
        CALL_CDECL(0x54a2d0, self);
    }
    return self;
}
