#include "../decomp.h"

/* destructor-style helper: calls base cleanup, optionally frees object, returns self */
GAME_FN(0x4a6660, THISCALL, uint32_t, sub_4a6660_4a6660, (uint32_t self, uint32_t flags)) {
    CALL_THIS(0x4a6680, self);
    if (flags & 1) {
        CALL_CDECL(0x54a2d0, self);
    }
    return self;
}
