#include "../decomp.h"

/* scalar deleting destructor: base cleanup, then optionally free the object */
GAME_FN(0x55c440, THISCALL, uint32_t *, SceneStack_Delete, (uint32_t *self, uint8_t flags)) {
    CALL(TextStyle_Destroy, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}
