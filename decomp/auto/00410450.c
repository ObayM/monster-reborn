#include "../decomp.h"

/* runs a constructor/method on this, then conditionally frees it; returns this */
GAME_FN(0x410450, THISCALL, void *, sub_410450_ConstructOrFree, (void *self, uint32_t flags)) {
    CALL_THIS(0x410470, self);
    if (flags & 1) {
        CALL_CDECL(0x54a2d0, self);
    }
    return self;
}
