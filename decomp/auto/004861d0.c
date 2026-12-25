#include "../decomp.h"

/* destructor-style cleanup: resets vtable, frees owned buffer if flagged, and optionally frees the object itself */
GAME_FN(0x4861d0, THISCALL, uint32_t *, IntArray_Delete, (uint32_t *self, uint32_t flags)) {
    uint32_t owned = self[1];
    self[0] = ADDR(IntArray_Vtable);
    if (owned != 0) {
        if (*(uint8_t *)((uint8_t *)self + 8) != 0) {
            CALL(Mem_Free, owned);
            *(uint8_t *)((uint8_t *)self + 8) = 0;
        }
    }
    self[1] = 0;
    if ((flags & 1) != 0) {
        CALL(Mem_Free, self);
    }
    return self;
}
