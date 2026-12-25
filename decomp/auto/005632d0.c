#include "../decomp.h"

GAME_FN(0x5632d0, THISCALL, uint32_t, Text_Delete, (uint32_t self, uint32_t flags)) {
    CALL(Text_Destroy, self);
    if ((flags & 1) != 0) {
        CALL(sub_54a2d0, self);
    }
    return self;
}
