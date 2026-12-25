#include "../decomp.h"

/* scalar deleting destructor: destroys the slide and frees it when the delete flag is set */
GAME_FN(0x547560, THISCALL, uint32_t, Slide_Delete, (void *self, uint32_t flags)) {
    CALL(Slide_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return (uint32_t)self;
}
