#include "../decomp.h"

/* deleting destructor for an exception object: destroy, then free if flag bit 0 set */
GAME_FN(0x5c5fa9, THISCALL, uint32_t, Exception_DeletingDtor_5c5fa9, (void *self, uint32_t flag)) {
    CALL_THIS(0x5c604c, self);
    if (flag & 1) {
        CALL_CDECL(0x54a2d0, self);
    }
    return (uint32_t)self;
}
