#include "../decomp.h"

/* destructor/scalar-deleting wrapper: runs cleanup, then frees object if delete flag set */
GAME_FN(0x40fb50, THISCALL, uint32_t, sub_40fb50, (uint32_t self, uint8_t flags)) {
    CALL_THIS(0x40fa00, self);
    if (flags & 1) {
        CALL_CDECL(0x54a2d0, self);
    }
    return self;
}
