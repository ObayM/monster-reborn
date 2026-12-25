#include "../decomp.h"

/* scalar deleting destructor: runs destructor and optionally frees the object */
GAME_FN(0x43f500, THISCALL, uint32_t, ScalarDeletingDtor_43f500, (uint32_t self, uint32_t flags)) {
    CALL(Obj_Construct_43f520, self);
    if ((flags & 1) != 0) {
        CALL(sub_54a2d0, self);
    }
    return self;
}
