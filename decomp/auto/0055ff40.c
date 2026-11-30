#include "../decomp.h"

/* scalar deleting destructor: runs the destructor body, frees the object if bit 0 of flags is set */
GAME_FN(0x55ff40, THISCALL, uint32_t, sub_55ff40_55ff40, (uint32_t self, uint32_t flags)) {
    CALL_THIS(0x55ff60, self);
    if (flags & 1) {
        CALL_CDECL(0x54a2d0, self);
    }
    return self;
}
