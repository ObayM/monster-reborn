#include "../decomp.h"

/* scalar deleting destructor: restores vtable, frees owned buffer, optionally frees self */
GAME_FN(0x477df0, THISCALL, uint32_t *, AutoArray_Delete, (uint32_t *self, uint32_t flags)) {
    uint32_t buffer = self[1];
    self[0] = ADDR(AutoArray_Vtable);
    if (buffer != 0 && FIELD(uint8_t, self, 0x8) != 0) {
        CALL(Mem_Free, buffer);
        FIELD(uint8_t, self, 0x8) = 0;
    }
    self[1] = 0;
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}
