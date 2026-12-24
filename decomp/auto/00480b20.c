#include "../decomp.h"

/* calls a base cleanup routine, then optionally releases the object when flag bit 0 is set */
GAME_FN(0x480b20, THISCALL, uint32_t, sub_480b20_480b20, (uint32_t self, uint32_t flags)) {
    CALL_THIS(0x44d840, self);
    if ((flags & 1) != 0) {
        CALL_CDECL(0x54a2d0, self);
    }
    return self;
}
