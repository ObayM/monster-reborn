#include "../decomp.h"

/* destructor-style helper: runs cleanup at 0x456240, then optionally frees the object */
GAME_FN(0x456220, THISCALL, uint32_t, sub_456220, (uint32_t self, uint32_t flags)) {
    CALL_THIS(0x456240, self);
    if (flags & 1) {
        CALL_CDECL(0x54a2d0, self);
    }
    return self;
}
