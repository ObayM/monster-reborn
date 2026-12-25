#include "../decomp.h"

/* likely a deleting-destructor thunk: runs destructor body, optionally frees the object */
GAME_FN(0x464430, THISCALL, uint32_t, sub_464430, (uint32_t self, uint32_t flags)) {
    CALL(sub_464450, self);
    if (flags & 1) {
        CALL(sub_54a2d0, self);
    }
    return self;
}
