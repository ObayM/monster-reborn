#include "../decomp.h"

/* destructor: runs cleanup then conditionally frees the object, returns this */
GAME_FN(0x4a87c0, THISCALL, uint32_t, RectList_Delete, (uint32_t self, uint32_t flags)) {
    CALL(RectList_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}
