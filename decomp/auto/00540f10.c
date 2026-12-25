#include "../decomp.h"

/* destructor-style: sets vtable pointer, and frees the object when flag bit 0 is set */
GAME_FN(0x540f10, THISCALL, uint32_t, sub_540f10, (uint32_t self, uint32_t flags)) {
    *(uint32_t *)self = STR(0x5dc838, "$<\\");
    if (flags & 1) {
        CALL(sub_54a2d0, self);
    }
    return self;
}
