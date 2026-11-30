#include "../decomp.h"

/* scalar deleting destructor */
GAME_FN(0x5462d0, THISCALL, void *, sub_5462d0, (void *self, uint32_t flags)) {
    CALL_THIS(0x5462f0, self);
    if (flags & 1) {
        CALL_CDECL(0x54a2d0, self);
    }
    return self;
}
