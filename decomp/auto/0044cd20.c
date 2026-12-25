#include "../decomp.h"

GAME_FN(0x44cd20, THISCALL, uint32_t, DuelPointer_Delete, (uint32_t *self, uint8_t flags)) {
    *self = ADDR(DuelPointer_Vtable);
    if (flags & 1)
        CALL(Mem_Free, self);
    return (uint32_t)self;
}
