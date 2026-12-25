#include "../decomp.h"

GAME_FN(0x48cbb0, THISCALL, uint32_t, TutorialBustUp_Delete, (void *self, uint32_t flags)) {
    CALL(TutorialBustUp_Destruct, self);
    if ((flags & 1) != 0) {
        CALL(Mem_Free, self);
    }
    return (uint32_t)self;
}
