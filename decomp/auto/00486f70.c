#include "../decomp.h"

/* releases a reference-counted member, resets subobjects, and runs base cleanup */
GAME_FN(0x486f70, THISCALL, uint32_t, sub_486f70, (uint8_t *self)) {
    uint32_t p = FIELD(uint32_t, self, 0xa8);
    if (p != 0) {
        uint8_t *q = (uint8_t *)(p - 1);
        uint8_t c = *q;
        if (c == 0 || c == 0xff) {
            CALL_CDECL(0x54a2d0, q);
        } else {
            *q = (uint8_t)(c - 1);
        }
    }
    FIELD(uint32_t, self, 0xa8) = 0;
    FIELD(uint32_t, self, 0xac) = 0;
    FIELD(uint32_t, self, 0xb0) = 0;
    FIELD(uint32_t, self, 0x28) = 0x5da4b0;

    CALL_THIS(GAME_VAR(uint32_t, 0x5da4c4), self + 0x28, 0x7fffffff);
    CALL_THIS(0x413950, self + 0x84,
              FIELD(uint32_t, self, 0x88),
              FIELD(uint32_t, self, 0x8c));
    CALL_THIS(0x41cd70, self + 0x84);
    CALL_THIS(0x549630, self + 0x28);
    return CALL_THIS(0x45cfe0, self);
}
