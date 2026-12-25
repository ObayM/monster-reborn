#include "../decomp.h"

/* scalar deleting destructor: run destructor, then free the object if the delete flag is set */
GAME_FN(0x43e4d0, THISCALL, uint32_t, DialogButton_Delete, (void *self, uint32_t flags)) {
    CALL(DialogButton_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return (uint32_t)self;
}
