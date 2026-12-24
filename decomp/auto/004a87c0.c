#include "../decomp.h"

/* destructor: runs cleanup then conditionally frees the object, returns this */
GAME_FN(0x4a87c0, THISCALL, uint32_t, sub_4a87c0, (uint32_t self, uint32_t flags)) {
    CALL_THIS(0x4a86c0, self);
    if (flags & 1) {
        CALL_CDECL(0x54a2d0, self);
    }
    return self;
}
