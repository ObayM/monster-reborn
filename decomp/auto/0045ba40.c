#include "../decomp.h"

/* scalar deleting destructor: runs the destructor, frees the object if flag bit 0 is set, returns this */
GAME_FN(0x45ba40, THISCALL, uint32_t, sub_45ba40, (uint32_t self, uint32_t flags)) {
    CALL(SharedRef_Release_45b910, self);
    if (flags & 1) {
        CALL(sub_54a2d0, self);
    }
    return self;
}
