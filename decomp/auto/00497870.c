#include "../decomp.h"

/* scalar deleting destructor: runs the destructor body, frees the object if flag bit 0 is set, returns this */
GAME_FN(0x497870, THISCALL, void *, sub_497870, (void *self, uint32_t flags)) {
    CALL_THIS(0x497890, self);
    if (flags & 1) {
        CALL_CDECL(0x54a2d0, self);
    }
    return self;
}
