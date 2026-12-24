#include "../decomp.h"

/* deleting destructor: runs the destructor, then frees the object if the low flag bit is set */
GAME_FN(0x455eb0, THISCALL, uint32_t, sub_455eb0, (uint32_t self, uint32_t flags)) {
    CALL_THIS(0x455ed0, (void *)self);
    if (flags & 1) {
        CALL_CDECL(0x54a2d0, (void *)self);
    }
    return self;
}
