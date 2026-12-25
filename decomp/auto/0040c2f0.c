#include "../decomp.h"

/* scalar deleting destructor */
GAME_FN(0x40c2f0, THISCALL, void *, DeletingDestructor_40c2f0, (void *self, uint32_t flags)) {
    CALL(SharedRef_Dtor_40c240, self);
    if (flags & 1) {
        CALL(sub_54a2d0, self);
    }
    return self;
}
