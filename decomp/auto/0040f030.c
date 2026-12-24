#include "../decomp.h"

/* runs the destructor then, if flag bit 0 is set, frees the object */
GAME_FN(0x40f030, THISCALL, uint32_t, sub_40f030, (uint32_t self, uint32_t flags)) {
    CALL_THIS(0x40f020, self);
    if (flags & 1) {
        CALL_CDECL(0x54a2d0, self);
    }
    return self;
}
