#include "../decomp.h"

/* scalar deleting destructor: restores vtable, frees owned buffer, optionally frees self */
GAME_FN(0x477df0, THISCALL, uint32_t *, sub_477df0, (uint32_t *self, uint32_t flag)) {
    uint32_t buf = FIELD(uint32_t, self, 0x4);
    FIELD(uint32_t, self, 0x0) = 0x5db838;
    if (buf != 0 && FIELD(uint8_t, self, 0x8) != 0) {
        CALL_CDECL(0x54a2d0, buf);
        FIELD(uint8_t, self, 0x8) = 0;
    }
    uint8_t al = ORIG_STACK(uint8_t, 0x8);
    FIELD(uint32_t, self, 0x4) = 0;
    if (al & 1) {
        CALL_CDECL(0x54a2d0, self);
    }
    return self;
}
