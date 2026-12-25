#include "../decomp.h"

/* frees the array's buffer if this object owns it, and the object itself when asked to */
GAME_FN(0x4861d0, THISCALL, uint32_t *, IntArray_Delete, (uint32_t *self, uint32_t flags)) {
    uint32_t items = self[1];
    self[0] = ADDR(IntArray_Vtable);
    if (items != 0 && FIELD(uint8_t, self, 8) != 0) {
        CALL(Mem_Free, items);
        FIELD(uint8_t, self, 8) = 0;
    }
    self[1] = 0;
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}
