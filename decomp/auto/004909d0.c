#include "../decomp.h"

GAME_FN(0x4909d0, THISCALL, uint32_t, ScalarDeletingDestructor_4909d0, (uint32_t self, uint32_t flags)) {
    CALL(SharedRef_Release_490950, self);
    if (flags & 1) {
        CALL(sub_54a2d0, self);
    }
    return self;
}
