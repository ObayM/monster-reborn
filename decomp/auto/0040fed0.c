#include "../decomp.h"

/* destructor-style cleanup wrapper, optionally frees the object */
GAME_FN(0x40fed0, THISCALL, uint32_t, sub_40fed0, (uint32_t self, uint32_t flags)) {
    CALL_THIS(0x40fd10, self);
    if (flags & 1) {
        CALL_CDECL(0x54a2d0, self);
    }
    return self;
}
