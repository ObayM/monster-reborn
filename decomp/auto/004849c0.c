#include "../decomp.h"

/* scalar deleting destructor: calls destructor, then frees memory if flags & 1 */
GAME_FN(0x4849c0, THISCALL, void *, JankenScreen_Delete, (void *self, uint32_t flags)) {
    CALL(JankenScreen_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}
