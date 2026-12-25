#include "../decomp.h"

/* scalar deleting destructor: runs the class destructor, then frees the object if the low flag bit is set */
GAME_FN(0x495260, THISCALL, uint32_t, Object_DeletingDtor_495260, (uint32_t self, uint32_t flags)) {
    CALL(SharedRef_Dtor_495190, self);
    if (flags & 1) {
        CALL(sub_54a2d0, self);
    }
    return self;
}
