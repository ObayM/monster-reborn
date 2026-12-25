#include "../decomp.h"

GAME_FN(0x565360, THISCALL, uint32_t *, Timer_Delete, (uint32_t *self, uint32_t flags)) {
    CALL(Timer_Destroy, self);
    if ((flags & 1) != 0) {
        CALL(Mem_Free, self);
    }
    return self;
}
