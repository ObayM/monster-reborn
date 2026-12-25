#include "../decomp.h"

/* destructor: runs base dtor, sets vtable at +0x6c, optionally deletes self */
GAME_FN(0x490760, THISCALL, uint32_t, Music_Delete, (uint32_t self, uint32_t flags)) {
    CALL(Music_Destruct, self);
    FIELD(uint32_t, self, 0x6c) = ADDR(Music_BaseVtable);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}
