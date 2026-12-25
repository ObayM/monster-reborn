#include "../decomp.h"

/* destructor-style: sets vtable pointer, and frees the object when flag bit 0 is set */
GAME_FN(0x540f10, THISCALL, uint32_t, GameFile_DeleteBase, (uint32_t self, uint32_t flags)) {
    *(uint32_t *)self = ADDR(GameFile_BaseVtable);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}
