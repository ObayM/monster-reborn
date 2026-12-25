#include "../decomp.h"

/* scalar deleting destructor: run destructor, optionally free via operator delete, return this */
GAME_FN(0x43a5e0, THISCALL, uint32_t, Popup_Delete, (void *self, uint32_t flags)) {
    CALL(Popup_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return (uint32_t)self;
}
