#include "../decomp.h"

/* runs a base-class routine on this, then optionally frees this via the scalar deleting destructor helper */
GAME_FN(0x47cde0, THISCALL, uint32_t, sub_47cde0, (uint32_t self, uint32_t flags)) {
    CALL_THIS(0x47cf20, self);
    if ((flags & 1) != 0) {
        CALL_CDECL(0x54a2d0, self);
    }
    return self;
}
