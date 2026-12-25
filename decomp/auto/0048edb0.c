#include "../decomp.h"

/* scalar deleting destructor: destroys the object and frees it when the delete flag is set */
GAME_FN(0x48edb0, THISCALL, uint32_t, sub_48edb0, (uint32_t self, uint32_t flags)) {
    CALL(SharedRef_Dtor_48ed30, self);
    if ((flags & 1) != 0) {
        CALL(sub_54a2d0, self);
    }
    return self;
}
