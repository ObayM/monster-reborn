#include "../decomp.h"

/* scalar deleting destructor: destroys the object and frees it when the delete flag is set */
GAME_FN(0x48edb0, THISCALL, uint32_t, SharedRef_DeleteModule, (uint32_t self, uint32_t flags)) {
    CALL(SharedRef_DestructModule, self);
    if ((flags & 1) != 0) {
        CALL(Mem_Free, self);
    }
    return self;
}
