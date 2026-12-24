#include "../decomp.h"

/* scalar deleting destructor: runs the destructor, then frees the object when flag bit 0 is set */
GAME_FN(0x5482f0, THISCALL, uint32_t, sub_5482f0, (uint32_t self, uint8_t flags)) {
    CALL_THIS(0x548310, self);
    if ((flags & 1) != 0) {
        CALL_CDECL(0x54a2d0, self);
    }
    return self;
}
