#include "../decomp.h"

/* deleting destructor: runs the destructor, optionally frees the object, returns this */
GAME_FN(0x474c80, THISCALL, uint32_t, Object_Destroy_474c80, (void *self, uint32_t flags)) {
    CALL_THIS(0x474970, self);
    if ((flags & 1) != 0) {
        CALL_CDECL(0x54a2d0, self);
    }
    return (uint32_t)self;
}
