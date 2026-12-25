#include "../decomp.h"

/* scalar deleting destructor */
GAME_FN(0x4847c0, THISCALL, void *, IntroScreen_Delete, (void *self, uint32_t flags)) {
    CALL(IntroScreen_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}
