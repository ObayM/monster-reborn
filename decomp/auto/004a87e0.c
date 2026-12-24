#include "../decomp.h"

/* scalar deleting destructor: run the destructor, then free the object if the delete flag is set */
GAME_FN(0x4a87e0, THISCALL, uint32_t, sub_4a87e0_dtor, (uint8_t *self, uint32_t flags)) {
    CALL_THIS(0x4a8800, self);
    if (flags & 1) {
        CALL_CDECL(0x54a2d0, self);
    }
    return (uint32_t)self;
}
