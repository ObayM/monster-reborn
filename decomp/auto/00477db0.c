#include "../decomp.h"

/* calls a base cleanup and, when the flags bit 0 is set, frees the object; returns this */
GAME_FN(0x477db0, THISCALL, uint32_t, sub_477db0, (uint32_t self, uint32_t flags)) {
    CALL(SharedRef_Dtor_477ae0, self);
    if (flags & 1) {
        CALL(sub_54a2d0, self);
    }
    return self;
}
