#include "../decomp.h"

/* deleting destructor: run the destructor, free the memory when asked, return the object */
GAME_FN(0x441940, THISCALL, uint32_t, RitualDialog_Delete, (uint32_t self, uint32_t flags)) {
    CALL(RitualDialog_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}
