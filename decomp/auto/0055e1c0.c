#include "../decomp.h"

/* scalar deleting destructor */
GAME_FN(0x55e1c0, THISCALL, void *, DeletingDtor_55e1c0, (void *self, uint32_t flags)) {
    CALL(sub_55e1e0, self);
    if (flags & 1) {
        CALL(sub_54a2d0, self);
    }
    return self;
}
