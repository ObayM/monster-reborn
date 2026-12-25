#include "../decomp.h"

/* scalar deleting destructor */
GAME_FN(0x40c310, THISCALL, void *, sub_40c310, (void *self, uint32_t flags)) {
    CALL(SharedRef_Dtor_40c330, self);
    if (flags & 1) {
        CALL(sub_54a2d0, self);
    }
    return self;
}
