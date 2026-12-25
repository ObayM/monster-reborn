#include "../decomp.h"

/* scalar deleting destructor: runs the destructor, optionally frees the object, returns this */
GAME_FN(0x451370, THISCALL, uint32_t, ExplosionEffect_Delete, (uint32_t self, uint32_t flags)) {
    CALL(ExplosionEffect_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}
