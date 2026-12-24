#include "../decomp.h"

/* destructor helper: run cleanup, then conditionally free the object; returns the object pointer */
GAME_FN(0x463be0, THISCALL, uint32_t, Object_Destruct_463be0, (uint32_t self, uint32_t flags)) {
    CALL_THIS(0x463a40, self);
    if (flags & 1) {
        CALL_CDECL(0x54a2d0, self);
    }
    return self;
}
