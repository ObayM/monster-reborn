#include "../decomp.h"

/* thiscall destructor-like cleanup: runs base cleanup and optionally frees the object */
GAME_FN(0x412760, THISCALL, uint32_t, sub_412760, (uint32_t self, uint32_t flags)) {
    CALL(SharedRef_Release_412410, self);
    if (flags & 1) {
        CALL(sub_54a2d0, self);
    }
    return self;
}
