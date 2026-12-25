#include "../decomp.h"

/* scalar deleting destructor: installs vtable and optionally frees the object */
GAME_FN(0x44cd20, THISCALL, uint32_t, DuelPointer_Delete, (uint32_t *self, uint8_t flags)) {
    self[0] = ADDR(DuelPointer_Vtable);
    if ((flags & 1) != 0) {
        CALL(Mem_Free, (uint32_t)self);
    }
    return (uint32_t)self;
}
