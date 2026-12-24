#include "../decomp.h"

/* scalar deleting destructor: sets the vtable and frees the object when the delete flag is set */
GAME_FN(0x491650, THISCALL, void *, sub_491650, (void *self, uint8_t flags)) {
    *(uint32_t *)self = 0x5dbf58;
    if (flags & 1) {
        CALL_CDECL(0x54a2d0, self);
    }
    return self;
}
