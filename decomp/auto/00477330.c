#include "../decomp.h"

/* calls base initialization, then optionally frees/deletes the object and returns this */
GAME_FN(0x477330, THISCALL, uint32_t, sub_477330, (uint32_t self, uint32_t flags)) {
    CALL(Object_Cleanup_46a930, self);
    if (flags & 1) {
        CALL(sub_54a2d0, self);
    }
    return self;
}
