#include "../decomp.h"

/* scalar deleting destructor: destroys the object, then frees it when the low flag bit is set */
GAME_FN(0x4849a0, THISCALL, uint32_t, sub_4849a0, (uint32_t self, uint32_t flags)) {
    CALL(sub_485200, self);
    if ((flags & 1) != 0) {
        CALL(sub_54a2d0, self);
    }
    return self;
}
