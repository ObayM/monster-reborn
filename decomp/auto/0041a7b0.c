#include "../types/std.h"

/* scalar deleting destructor: run the destructor, then free the object if the low flag bit is set */
GAME_FN(0x41a7b0, THISCALL, uint32_t, SharedRef_DeleteCardPicture, (SharedRef *self, uint32_t flags)) {
    CALL(SharedRef_DestructCardPicture, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return (uint32_t)(uintptr_t)self;
}
