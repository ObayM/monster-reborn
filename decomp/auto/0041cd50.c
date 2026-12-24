#include "../decomp.h"

GAME_FN(0x41cd50, THISCALL, uint32_t, SharedRef_ScalarDeletingDtor_41cd50, (void *self, uint32_t flags)) {
    CALL_THIS(0x41cc90, self);
    if (flags & 1) {
        CALL_CDECL(0x54a2d0, self);
    }
    return (uint32_t)self;
}
