#include "../decomp.h"

/* scalar deleting destructor: run destructor, then free object when flag bit 0 is set */
GAME_FN(0x412780, THISCALL, uint32_t, ScalarDeletingDtor_412780, (uint32_t self, uint32_t flags)) {
    CALL(SharedRef_Dtor_412630, self);
    if (flags & 1) {
        CALL(sub_54a2d0, self);
    }
    return self;
}
