#include "../decomp.h"

/* scalar deleting destructor: run destructor, free the object if flag bit 0 is set */
GAME_FN(0x54bc20, THISCALL, uint32_t, ScalarDeletingDestructor_54bc20, (uint32_t self, uint32_t flags)) {
    CALL_THIS(0x54bc40, (void *)self);
    if ((flags & 1) != 0) {
        CALL_CDECL(0x54a2d0, (void *)self);
    }
    return self;
}
