#include "../decomp.h"

/* calls the base destructor, then frees this if flag bit 0 is set */
GAME_FN(0x415440, THISCALL, uint32_t, sub_415440, (uint32_t self, uint8_t flags)) {
    CALL_THIS(0x415460, self);
    if (flags & 1) {
        CALL_CDECL(0x54a2d0, self);
    }
    return self;
}
