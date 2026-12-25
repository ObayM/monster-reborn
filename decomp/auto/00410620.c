#include "../decomp.h"

/* lets the stage go, freeing its memory when asked to */
GAME_FN(0x410620, THISCALL, uint32_t, Stage_Delete, (uint32_t self, uint32_t flags)) {
    CALL(Stage_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}
