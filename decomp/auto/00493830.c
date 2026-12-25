#include "../decomp.h"

/* calls base destructor, optionally frees the enclosing object, returns pointer to it */
GAME_FN(0x493830, THISCALL, uint32_t, WinApp_DeleteThunk, (uint32_t *self, uint32_t flags)) {
    CALL(WinApp_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self - 1);
    }
    return (uint32_t)(self - 1);
}
