#include "../decomp.h"

/* scalar deleting destructor */
GAME_FN(0x484820, THISCALL, void *, sub_484820, (void *self, uint32_t flags)) {
    CALL_THIS(0x484e50, self);
    if (flags & 1) {
        CALL_CDECL(0x54a2d0, self);
    }
    return self;
}
