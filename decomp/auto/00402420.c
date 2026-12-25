#include "../decomp.h"

/* deleting destructor: destroys the object, frees it when the caller passed delete */
GAME_FN(0x402420, THISCALL, uint32_t, DataFile_Delete, (void *self, uint8_t flags)) {
    CALL_THIS(0x402440, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return (uint32_t)self;
}
