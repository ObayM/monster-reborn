#include "../decomp.h"

/* scalar deleting destructor: destroys the object then, if the low flag bit is set, frees it */
GAME_FN(0x4430a0, THISCALL, uint32_t, sub_4430a0, (void *self, uint32_t flags)) {
    CALL_THIS(0x442fd0, self);
    if ((flags & 1) != 0) {
        CALL_CDECL(0x54a2d0, self);
    }
    return (uint32_t)self;
}
