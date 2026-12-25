#include "../decomp.h"

/* scalar deleting destructor: runs the destructor then frees the object when the low flag bit is set */
GAME_FN(0x448060, THISCALL, uint32_t, sub_448060, (uint32_t self, uint8_t flags)) {
    CALL(sub_448080, self);
    if (flags & 1) {
        CALL(sub_54a2d0, self);
    }
    return self;
}
