#include "../decomp.h"

GAME_FN(0x4a9b70, THISCALL, uint32_t, sub_4a9b70, (uint32_t self, uint32_t flags)) {
    CALL(Obj_ResetLinks, self);
    if (flags & 1) {
        CALL(sub_54a2d0, self);
    }
    return self;
}
