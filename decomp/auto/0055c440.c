#include "../decomp.h"

/* scalar deleting destructor: base cleanup, then optionally free the object */
GAME_FN(0x55c440, THISCALL, uint32_t *, Object_Delete_55c440, (uint32_t *self, uint8_t flags)) {
    CALL(TextState_Destroy, self);
    if (flags & 1) {
        CALL(sub_54a2d0, self);
    }
    return self;
}
