#include "../decomp.h"

/* constructor-like init followed by optional cleanup/deletion of the object */
GAME_FN(0x4523a0, THISCALL, void *, FusionEffect_Delete, (void *self, uint32_t flags)) {
    CALL(FusionEffect_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}
