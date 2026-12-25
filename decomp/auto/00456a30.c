#include "../decomp.h"

/* scalar deleting destructor: runs destructor, frees if flag bit 0 is set, returns this */
GAME_FN(0x456a30, THISCALL, uint32_t, sub_456a30, (uint32_t self, uint32_t flags)) {
    CALL(Obj_Destroy_456a50, self);
    if (flags & 1) {
        CALL(sub_54a2d0, self);
    }
    return self;
}
