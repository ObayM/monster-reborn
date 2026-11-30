#include "../decomp.h"

/* scalar deleting destructor */
GAME_FN(0x40c310, THISCALL, void *, sub_40c310, (void *self, uint32_t flags)) {
    CALL_THIS(0x40c330, self);
    if (flags & 1) {
        CALL_CDECL(0x54a2d0, self);
    }
    return self;
}
