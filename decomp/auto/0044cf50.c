#include "../types/screen.h"

/* Scalar deleting destructor: installs the base vtable and frees the object if bit 0 of flags is set */
GAME_FN(0x44cf50, THISCALL, uint32_t, Screen_DeleteUnused, (Screen *self, uint32_t flags)) {
    self->vtbl = ADDR(Screen_BaseVtable);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return (uint32_t)self;
}
