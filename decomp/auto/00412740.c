#include "../decomp.h"

/* calls base initializer, then optionally frees the object */
GAME_FN(0x412740, THISCALL, uint32_t, sub_412740, (void *self, uint32_t flags)) {
    CALL(SharedRef_Detach, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return (uint32_t)self;
}
