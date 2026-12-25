#include "../decomp.h"

/* destructor-style helper: runs cleanup at LayerLabel_Destruct, then optionally frees the object */
GAME_FN(0x456220, THISCALL, uint32_t, LayerLabel_Delete, (uint32_t self, uint32_t flags)) {
    CALL(LayerLabel_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}
