#include "../decomp.h"

/* destructor-like cleanup; deletes the object when flag bit 0 is set, returns this */
GAME_FN(0x449070, THISCALL, uint32_t, sub_449070, (uint32_t self, uint32_t flags)) {
    CALL_THIS(0x448f10, self);
    if ((flags & 1) != 0) {
        CALL_CDECL(0x54a2d0, self);
    }
    return self;
}
