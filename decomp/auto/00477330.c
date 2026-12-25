#include "../decomp.h"

/* calls base initialization, then optionally frees/deletes the object and returns this */
GAME_FN(0x477330, THISCALL, uint32_t, DashRect_Delete, (uint32_t self, uint32_t flags)) {
    CALL(DashRect_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}
