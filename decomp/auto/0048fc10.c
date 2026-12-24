#include "../decomp.h"

/* scalar deleting destructor */
GAME_FN(0x48fc10, THISCALL, uint32_t *, sub_48fc10, (uint32_t *self, uint32_t flags)) {
    *(uint32_t *)self = 0x5dbe20;
    if (flags & 1) {
        CALL_CDECL(0x54a2d0, self);
    }
    return self;
}
