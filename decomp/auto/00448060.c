#include "../decomp.h"

/* scalar deleting destructor: runs the destructor then frees the object when the low flag bit is set */
GAME_FN(0x448060, THISCALL, uint32_t, sub_448060, (uint32_t self, uint8_t flags)) {
    CALL_THIS(0x448080, self);
    if (flags & 1) {
        CALL_CDECL(0x54a2d0, self);
    }
    return self;
}
