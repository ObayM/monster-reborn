#include "../decomp.h"

/* scalar deleting destructor: runs the destructor, optionally frees the object, and returns its address */
GAME_FN(0x422010, THISCALL, void *, sub_422010, (void *self, uint8_t flags)) {
    CALL(SharedRef_Release_421eb0, self);
    if ((flags & 1) != 0) {
        CALL(sub_54a2d0, self);
    }
    return self;
}
