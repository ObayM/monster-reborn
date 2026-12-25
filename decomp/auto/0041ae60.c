#include "../decomp.h"

/* destructor helper: runs cleanup, then optionally frees the object, returning self */
GAME_FN(0x41ae60, THISCALL, uint32_t, sub_41ae60, (uint32_t self, uint32_t flags)) {
    CALL(sub_41aad0, self);
    if (flags & 1) {
        CALL(sub_54a2d0, self);
    }
    return self;
}
