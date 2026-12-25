#include "../decomp.h"

/* destructor-style cleanup: run base cleanup, optionally free the object, and return it */
GAME_FN(0x496630, THISCALL, uint32_t, Lockable_Delete, (uint32_t self, uint32_t flags)) {
    CALL(Lockable_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}
