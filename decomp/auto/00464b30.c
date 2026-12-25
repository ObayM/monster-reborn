#include "../decomp.h"

/* scalar deleting destructor: runs the destructor, frees the object when flag bit 0 is set */
GAME_FN(0x464b30, THISCALL, void *, CardTile_Delete, (void *self, uint32_t flags)) {
    CALL(CardTile_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}
