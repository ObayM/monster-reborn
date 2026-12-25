#include "../decomp.h"

/* scalar deleting destructor: run destructor body, optionally free memory, return this */
GAME_FN(0x441e80, THISCALL, uint32_t, sub_441e80, (uint32_t self, uint32_t flags)) {
    CALL(Object_Cleanup_441ea0, self);
    if (flags & 1) {
        CALL(sub_54a2d0, self);
    }
    return self;
}
