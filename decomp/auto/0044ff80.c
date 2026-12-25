#include "../decomp.h"

/* scalar deleting destructor: run destructor, free if flags bit 0 set */
GAME_FN(0x44ff80, THISCALL, uint32_t, sub_44ff80, (void *self, uint32_t flags)) {
    CALL(Obj_Cleanup_44ffa0, self);
    if (flags & 1) {
        CALL(sub_54a2d0, self);
    }
    return (uint32_t)self;
}
