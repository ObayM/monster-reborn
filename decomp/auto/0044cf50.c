#include "../decomp.h"

/* scalar deleting destructor: installs vtable and optionally frees the object */
GAME_FN(0x44cf50, THISCALL, uint32_t, Screen_DeleteUnused, (uint32_t self, uint32_t flags)) {
    *(uint32_t *)self = ADDR(Screen_BaseVtable);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}
