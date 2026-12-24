#include "../decomp.h"

/* scalar deleting destructor: runs the real destructor, then frees the object when the flag bit 0 is set */
GAME_FN(0x41cd10, THISCALL, uint32_t, sub_41cd10, (uint32_t *self, uint32_t flags)) {
    CALL_THIS(0x41cb60, self);
    if (flags & 1) {
        CALL_CDECL(0x54a2d0, self);
    }
    return (uint32_t)self;
}
