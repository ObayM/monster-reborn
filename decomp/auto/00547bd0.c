#include "../decomp.h"

/* scalar deleting destructor: runs the destructor, then frees the object if bit 0 of flags is set */
GAME_FN(0x547bd0, THISCALL, uint32_t, sub_547bd0, (uint32_t self, uint32_t flags)) {
    CALL(sub_547c50, self);
    if (flags & 1) {
        CALL(sub_54a2d0, self);
    }
    return self;
}
