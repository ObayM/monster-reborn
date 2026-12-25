#include "../decomp.h"

/* scalar deleting destructor: destroys the screen, then frees it when bit 0 of flags is set */
GAME_FN(0x4849c0, THISCALL, void *, JankenScreen_Delete, (void *self, uint32_t flags)) {
    CALL(JankenScreen_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}
