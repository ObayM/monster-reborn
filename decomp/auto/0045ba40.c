#include "../decomp.h"

/* scalar deleting destructor: runs the destructor, frees the object if flag bit 0 is set, returns this */
GAME_FN(0x45ba40, THISCALL, uint32_t, SharedRef_DeleteTextObject, (uint32_t self, uint32_t flags)) {
    CALL(SharedRef_DestructTextObject, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}
