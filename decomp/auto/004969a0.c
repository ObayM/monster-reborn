#include "../decomp.h"

/* deletes the object (operator delete) when the flag bit 0 is set */
GAME_FN(0x4969a0, THISCALL, uint32_t, CanvasRef_Delete, (uint32_t *self, uint32_t flags)) {
    CALL(CanvasRef_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return (uint32_t)self;
}
