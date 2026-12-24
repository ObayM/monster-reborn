#include "../decomp.h"

/* destructor helper: run cleanup, optionally free the object if flag bit 0 is set */
GAME_FN(0x549610, THISCALL, void *, sub_549610, (void *self, uint8_t flags)) {
    CALL_THIS(0x549630, self);
    if (flags & 1) {
        CALL_CDECL(0x54a2d0, self);
    }
    return self;
}
