#include "../decomp.h"

/* constructor body; frees the object via 0x54a2d0 when the flags byte has bit 0 set */
GAME_FN(0x43f3b0, THISCALL, uint32_t, sub_43f3b0, (uint32_t self, uint32_t flags)) {
    CALL_THIS(0x43f3d0, self);
    if ((flags & 1) != 0) {
        CALL_CDECL(0x54a2d0, self);
    }
    return self;
}
