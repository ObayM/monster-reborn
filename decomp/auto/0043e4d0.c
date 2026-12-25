#include "../decomp.h"

/* scalar deleting destructor: run destructor, then free the object if the delete flag is set */
GAME_FN(0x43e4d0, THISCALL, uint32_t, sub_43e4d0, (void *self, uint32_t flags)) {
    CALL(GameObj_Destructor, self);
    if (flags & 1) {
        CALL(sub_54a2d0, self);
    }
    return (uint32_t)self;
}
