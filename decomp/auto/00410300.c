#include "../decomp.h"

/* destructor: runs the base destructor, then frees the object when flag bit 0 is set */
GAME_FN(0x410300, THISCALL, uint32_t, sub_410300, (uint8_t *self, uint32_t flags)) {
    CALL_THIS(0x410640, self);
    if (flags & 1) {
        CALL_CDECL(0x54a2d0, self);
    }
    return (uint32_t)self;
}
