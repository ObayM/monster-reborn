#include "../decomp.h"

/* destructor-like wrapper: runs cleanup, then optionally frees the object */
GAME_FN(0x41f760, THISCALL, uint32_t, sub_41f760, (uint32_t self, uint32_t flags)) {
    CALL(sub_41f780, (void *)self);
    if ((flags & 1) != 0) {
        CALL(sub_54a2d0, self);
    }
    return self;
}
