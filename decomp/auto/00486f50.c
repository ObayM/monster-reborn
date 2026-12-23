#include "../decomp.h"

/* scalar deleting destructor: destroys the object, frees it when flag bit 0 is set, returns this */
GAME_FN(0x486f50, THISCALL, uint32_t, sub_486f50, (uint32_t self, uint32_t flags)) {
    CALL_THIS(0x486f70, self);
    if ((uint8_t)flags & 1) {
        CALL_CDECL(0x54a2d0, self);
    }
    return self;
}
