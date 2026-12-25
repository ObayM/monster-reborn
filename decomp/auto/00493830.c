#include "../decomp.h"

/* calls base initializer, optionally frees/destroys the enclosing object, returns pointer to it */
GAME_FN(0x493830, THISCALL, uint32_t, WinApp_DeleteThunk, (uint32_t *self, uint32_t flags)) {
    CALL(WinApp_Destruct, self);
    if ((flags & 1) != 0) {
        CALL(Mem_Free, (uint32_t)(self - 1));
    }
    return (uint32_t)(self - 1);
}
