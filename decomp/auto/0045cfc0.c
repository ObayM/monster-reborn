#include "../decomp.h"

/* deleting destructor: runs the destructor body, frees the object when flag bit 0 is set, returns this */
GAME_FN(0x45cfc0, THISCALL, uint32_t, ScreenObject_Delete, (uint32_t *self, uint8_t flags)) {
    CALL(ScreenObject_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return (uint32_t)self;
}
