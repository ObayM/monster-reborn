#include "../decomp.h"

/* scalar deleting destructor: destroys the screen, then frees it when bit 0 of flags is set */
GAME_FN(0x484a20, THISCALL, uint32_t, TutorialMenu_Delete, (uint32_t self, uint32_t flags)) {
    CALL(TutorialMenu_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}
