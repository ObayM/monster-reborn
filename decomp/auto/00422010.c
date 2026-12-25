#include "../decomp.h"

/* scalar deleting destructor: runs the destructor, optionally frees the object, and returns its address */
GAME_FN(0x422010, THISCALL, void *, SharedRef_DeleteLanGame, (void *self, uint8_t flags)) {
    CALL(SharedRef_DestructLanGame, self);
    if ((flags & 1) != 0) {
        CALL(Mem_Free, self);
    }
    return self;
}
