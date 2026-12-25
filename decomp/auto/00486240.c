#include "../decomp.h"

/* scalar deleting destructor: run base destructor, and free this if the delete flag is set */
GAME_FN(0x486240, THISCALL, uint32_t, sub_486240, (void *self, uint8_t flags)) {
    CALL(SharedRef_Destroy_486150, self);
    if (flags & 1) {
        CALL(sub_54a2d0, self);
    }
    return (uint32_t)self;
}
