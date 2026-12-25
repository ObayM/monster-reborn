#include "../decomp.h"

GAME_FN(0x566690, THISCALL, uint32_t *, Window_Delete, (uint32_t *self, uint32_t flags)) {
    CALL(Window_Destroy, self);
    if (flags & 1) {
        CALL(sub_54a2d0, self);
    }
    return self;
}
