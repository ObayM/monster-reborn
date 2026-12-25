#include "../decomp.h"

/* scalar deleting destructor: destroys the object, then frees it if flags bit 0 is set */
GAME_FN(0x44cc20, THISCALL, uint32_t, Obj_Delete, (uint32_t *self, uint32_t flags)) {
    CALL(Obj_Destroy_41eed0, self);
    if (flags & 1) {
        CALL(sub_54a2d0, self);
    }
    return (uint32_t)self;
}
