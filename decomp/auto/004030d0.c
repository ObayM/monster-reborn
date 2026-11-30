#include "../decomp.h"

/* scalar deleting destructor: runs the base destructor, then frees the object if bit 0 of flags is set */
GAME_FN(0x4030d0, THISCALL, uint32_t, DeletingDtor_4030d0, (uint32_t self, uint32_t flags)) {
    CALL_THIS(0x445230, self);
    if (flags & 1) {
        CALL_CDECL(0x54a2d0, self);
    }
    return self;
}
