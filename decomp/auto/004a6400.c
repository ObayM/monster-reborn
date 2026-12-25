#include "../decomp.h"

/* scalar deleting destructor: calls destructor and conditionally frees memory */
GAME_FN(0x4a6400, THISCALL, void *, DirectInput_Delete, (void *self, uint32_t flags)) {
    CALL(DirectInput_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}
