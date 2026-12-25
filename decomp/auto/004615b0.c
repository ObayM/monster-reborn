#include "../decomp.h"

/* scalar deleting destructor: runs destructor, optionally frees object, returns this */
GAME_FN(0x4615b0, THISCALL, uint32_t, Panel_Delete, (uint32_t self, uint32_t flags)) {
    CALL(UiObject_Destruct, self);
    if ((flags & 1) != 0) {
        CALL(Mem_Free, self);
    }
    return self;
}
