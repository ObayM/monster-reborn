#include "../decomp.h"

/* scalar deleting destructor */
GAME_FN(0x4969c0, THISCALL, void *, sub_4969c0, (void *self, uint32_t flags)) {
    CALL_THIS(0x4969e0, self);
    if (flags & 1) {
        CALL_CDECL(0x54a2d0, self);
    }
    return self;
}
