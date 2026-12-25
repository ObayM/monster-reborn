#include "../decomp.h"

/* scalar deleting destructor: destroy the object, then optionally free it */
GAME_FN(0x5662e0, THISCALL, void *, ScalarDeletingDestructor_5662e0, (void *self, uint32_t flags)) {
    CALL(sub_566300, self);
    if (flags & 1) {
        CALL(sub_54a2d0, self);
    }
    return self;
}
