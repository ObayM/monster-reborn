#include "../decomp.h"

/* deleting destructor: run destructor, optionally free, return this */
GAME_FN(0x441940, THISCALL, uint32_t, RitualDialog_Delete, (uint32_t self, uint32_t flags)) {
    CALL(RitualDialog_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}
