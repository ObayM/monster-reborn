#include "../decomp.h"

/* deleting destructor: runs the destructor and optionally frees the object */
GAME_FN(0x458330, THISCALL, uint32_t, BoardEffect_Delete, (uint32_t self, uint32_t flags)) {
    CALL(BoardEffect_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}
