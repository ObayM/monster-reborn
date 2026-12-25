#include "../decomp.h"

/* likely scalar deleting destructor: runs base destructor and optionally frees */
GAME_FN(0x5440b0, THISCALL, uint32_t, ScalarDeletingDtor_5440b0, (void *self, uint32_t flags)) {
    CALL(Node_ResetAndDetach, self);
    if (flags & 1) {
        CALL(sub_54a2d0, self);
    }
    return (uint32_t)self;
}
