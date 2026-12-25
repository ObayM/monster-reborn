#include "../decomp.h"

/* scalar deleting destructor: run destructor, free if bit 0 set, return this */
GAME_FN(0x46ef90, THISCALL, uint32_t, sub_46ef90, (uint32_t self, uint32_t flags)) {
    CALL(sub_46efb0, self);
    if ((flags & 1) != 0) {
        CALL(sub_54a2d0, self);
    }
    return self;
}
