#include "../decomp.h"

/* scalar deleting destructor: runs destructor, frees object if flag bit 0 set */
GAME_FN(0x54baf0, THISCALL, uint32_t, sub_54baf0, (void *self, uint32_t flags)) {
    CALL_THIS(0x54b7c0, self);
    if (flags & 1) {
        CALL_CDECL(0x54a2d0, self);
    }
    return (uint32_t)self;
}
