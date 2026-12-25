#include "../decomp.h"

/* destructor-style helper: calls base cleanup, optionally frees object, returns self */
GAME_FN(0x4a6660, THISCALL, uint32_t, DirectKeyboard_Delete, (uint32_t self, uint32_t flags)) {
    CALL(DirectKeyboard_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}
