#include "../decomp.h"

/* scalar deleting destructor: sets vtable, frees object when flags bit 0 is set, returns this */
GAME_FN(0x490740, THISCALL, uint32_t, sub_490740, (uint32_t *self, uint32_t flags)) {
    *self = STR(0x5dbed0, "$<\\");
    if (flags & 1) {
        CALL(sub_54a2d0, self);
    }
    return (uint32_t)self;
}
