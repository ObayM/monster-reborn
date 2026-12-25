#include "../decomp.h"

/* scalar deleting destructor */
GAME_FN(0x544090, THISCALL, void *, ScalarDeletingDestructor_544090, (void *self, uint32_t flags)) {
    CALL(sub_543df0, self);
    if (flags & 1) {
        CALL(sub_54a2d0, self);
    }
    return self;
}
