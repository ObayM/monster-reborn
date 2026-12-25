#include "../decomp.h"

GAME_FN(0x44cce0, THISCALL, uint32_t *, DuelTransition_Delete, (uint32_t *self, uint32_t flags)) {
    *self = ADDR(DuelTransition_Vtable);
    DuelTransition_Instance = 0;
    if (flags & 1)
        CALL(Mem_Free, self);
    return self;
}
