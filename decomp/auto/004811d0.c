#include "../decomp.h"

/* calls base cleanup, optionally releases/deletes the object, and returns the object pointer */
GAME_FN(0x4811d0, THISCALL, uint32_t, sub_4811d0, (uint32_t self, uint32_t flags)) {
    CALL(Composite_Destroy, self);
    if ((flags & 1) != 0) {
        CALL(sub_54a2d0, self);
    }
    return self;
}
