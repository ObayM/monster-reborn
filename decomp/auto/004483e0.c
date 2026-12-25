#include "../decomp.h"

/* scalar deleting destructor: runs the destructor body, optionally frees the object, returns this */
GAME_FN(0x4483e0, THISCALL, uint32_t, ListScreen_Delete, (uint32_t self, uint32_t flags)) {
    CALL(ListScreen_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}
