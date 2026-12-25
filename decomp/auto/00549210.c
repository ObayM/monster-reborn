#include "../decomp.h"

/* scalar deleting destructor: runs destructor body, optionally frees object, returns this */
GAME_FN(0x549210, THISCALL, uint32_t, sub_549210, (uint32_t self, uint32_t flags)) {
    CALL(sub_549230, self);
    if ((flags & 1) != 0) {
        CALL(sub_54a2d0, self);
    }
    return self;
}
