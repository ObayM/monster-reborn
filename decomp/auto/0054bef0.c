#include "../decomp.h"

/* scalar deleting destructor: destroys the object, optionally frees it, returns this */
GAME_FN(0x54bef0, THISCALL, uint32_t, sub_54bef0, (uint32_t self, uint32_t flags)) {
    CALL_THIS(0x54bf10, self);
    if (flags & 1) {
        CALL_CDECL(0x54a2d0, self);
    }
    return self;
}
