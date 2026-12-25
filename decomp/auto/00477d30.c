#include "../decomp.h"

/* destructor-style cleanup: runs the base cleanup, then frees the object if the scalar-delete flag is set */
GAME_FN(0x477d30, THISCALL, uint32_t, SharedRef_DeleteBadge, (uint32_t self, uint32_t flags)) {
    CALL(SharedRef_DestructBadge, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}
