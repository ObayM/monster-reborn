#include "../decomp.h"

/* scalar deleting destructor: runs the destructor and frees the object if bit 0 of flags is set */
GAME_FN(0x415190, THISCALL, void *, sub_415190, (void *self, uint32_t flags)) {
    CALL(sub_4151b0, self);
    if (flags & 1) {
        CALL(sub_54a2d0, self);
    }
    return self;
}
