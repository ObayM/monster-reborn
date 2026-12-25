#include "../decomp.h"

/* scalar deleting destructor: runs the destructor and frees the object when the delete flag is set */
GAME_FN(0x449050, THISCALL, uint32_t, Destroy_449050, (uint32_t *self, uint32_t flags)) {
    CALL(SharedRef_Destroy_448e60, self);
    if (flags & 1) {
        CALL(sub_54a2d0, (uint32_t)self);
    }
    return (uint32_t)self;
}
