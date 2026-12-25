#include "../decomp.h"

/* base destructor, then frees the enclosing object when asked for and returns it */
GAME_FN(0x412220, THISCALL, uint32_t, GameThread_Delete, (uint32_t *self, uint32_t flags)) {
    CALL_THIS(0x412250, self);
    if (flags & 1) {
        CALL(Mem_Free, self - 1);
    }
    return (uint32_t)(self - 1);
}
