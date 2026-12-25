#include "../decomp.h"

/* scalar deleting destructor: run destructor at SharedRef_Release_45cd50, optionally free object, return this */
GAME_FN(0x45cdb0, THISCALL, uint32_t, ScalarDeletingDtor_45cdb0, (uint32_t self, uint32_t flags)) {
    CALL(SharedRef_Release_45cd50, self);
    if (flags & 1) {
        CALL(sub_54a2d0, self);
    }
    return self;
}
