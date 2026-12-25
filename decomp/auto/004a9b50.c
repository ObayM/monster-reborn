#include "../decomp.h"

/* destructor that optionally frees the object via its deleting path */
GAME_FN(0x4a9b50, THISCALL, uint32_t, RectArray_Delete, (uint32_t self, uint32_t flags)) {
    CALL(RectArray_Destruct, self);
    if ((flags & 1) != 0) {
        CALL(Mem_Free, self);
    }
    return self;
}
