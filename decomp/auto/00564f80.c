#include "../decomp.h"

GAME_FN(0x564f80, THISCALL, uint32_t, Thread_Delete, (uint32_t self, uint32_t flags)) {
    CALL(Thread_Destroy, self);
    if (flags & 1) {
        CALL(sub_54a2d0, self);
    }
    return self;
}
