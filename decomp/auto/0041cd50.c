#include "../decomp.h"

GAME_FN(0x41cd50, THISCALL, uint32_t, SharedRef_ScalarDeletingDtor, (void *self, uint32_t flags)) {
    CALL(SharedRef_Dtor_41cc90, self);
    if (flags & 1) {
        CALL(sub_54a2d0, self);
    }
    return (uint32_t)self;
}
