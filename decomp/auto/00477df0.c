#include "../decomp.h"

/* scalar deleting destructor: restores vtable, frees owned buffer, optionally frees self */
GAME_FN(0x477df0, THISCALL, uint32_t *, AutoArray_Delete, (uint32_t *self, uint32_t flag)) {
    uint32_t buf = FIELD(uint32_t, self, 0x4);
    FIELD(uint32_t, self, 0x0) = ADDR(AutoArray_Vtable);
    if (buf != 0 && FIELD(uint8_t, self, 0x8) != 0) {
        CALL(Mem_Free, buf);
        FIELD(uint8_t, self, 0x8) = 0;
    }
    FIELD(uint32_t, self, 0x4) = 0;
    if (flag & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}
