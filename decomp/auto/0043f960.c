#include "../decomp.h"

/* scalar deleting destructor: run destructor, optionally free object, return this */
GAME_FN(0x43f960, THISCALL, uint32_t, sub_43f960, (uint32_t self, uint8_t flags)) {
    CALL(Obj_Teardown, self);
    if ((flags & 1) != 0) {
        CALL(sub_54a2d0, self);
    }
    return self;
}
