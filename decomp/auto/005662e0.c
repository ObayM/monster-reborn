#include "../decomp.h"

/* scalar deleting destructor: destroy the object, then optionally free it */
GAME_FN(0x5662e0, THISCALL, void *, KeyBindings_Delete, (void *self, uint32_t flags)) {
    CALL(KeyBindings_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}
