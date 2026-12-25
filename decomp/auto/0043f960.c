#include "../decomp.h"

/* scalar deleting destructor: run the destructor, free the memory when asked to */
GAME_FN(0x43f960, THISCALL, uint32_t, YesNoDialog_Delete, (void *self, uint8_t flags)) {
    CALL(YesNoDialog_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return (uint32_t)self;
}
