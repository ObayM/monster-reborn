#include "../decomp.h"

/* scalar deleting destructor: runs the destructor, then frees the object if flag bit 0 is set */
GAME_FN(0x43d310, THISCALL, uint32_t, sub_43d310, (void *self, uint32_t flags)) {
    CALL_THIS(0x43d330, self);
    if (flags & 1) {
        CALL_CDECL(0x54a2d0, self);
    }
    return (uint32_t)self;
}
