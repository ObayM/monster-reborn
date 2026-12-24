#include "../decomp.h"

/* destructor-style cleanup: resets vtable, frees owned buffer if flagged, and optionally frees the object itself */
GAME_FN(0x4861d0, THISCALL, uint32_t *, sub_4861d0, (uint32_t *self, uint32_t flags)) {
    uint32_t owned = self[1];
    self[0] = 0x5dbd20;
    if (owned != 0) {
        if (*(uint8_t *)((uint8_t *)self + 8) != 0) {
            CALL_CDECL(0x54a2d0, owned);
            *(uint8_t *)((uint8_t *)self + 8) = 0;
        }
    }
    self[1] = 0;
    if ((flags & 1) != 0) {
        CALL_CDECL(0x54a2d0, self);
    }
    return self;
}
