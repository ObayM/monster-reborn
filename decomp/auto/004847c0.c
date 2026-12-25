#include "../decomp.h"

/* scalar deleting destructor */
GAME_FN(0x4847c0, THISCALL, void *, DeletingDestructor_4847c0, (void *self, uint32_t flags)) {
    CALL(sub_484d30, self);
    if (flags & 1) {
        CALL(sub_54a2d0, self);
    }
    return self;
}
