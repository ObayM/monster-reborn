#include "../decomp.h"

/* destructor-style cleanup: runs base cleanup, then frees the object if the scalar-delete flag is set */
GAME_FN(0x477d30, THISCALL, uint32_t, sub_477d30, (uint32_t self, uint32_t flags)) {
    CALL(SharedRef_ReleaseAndReset, self);
    if (flags & 1) {
        CALL(sub_54a2d0, self);
    }
    return self;
}
