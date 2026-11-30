#include "../decomp.h"

/* destructor: releases the refcounted buffer at +0x98, tears down the embedded sub-object at +0x18, and resets the vtable */
GAME_FN(0x484d30, THISCALL, void, sub_484d30, (uint8_t *self)) {
    uint8_t *sub = self + 0x18;
    uint8_t *buf = FIELD(uint8_t *, self, 0x98);

    if (buf != NULL) {
        uint8_t *hdr = buf - 1;
        uint8_t c = *hdr;
        if (c == 0 || c == 0xff) {
            CALL_CDECL(0x54a2d0, hdr);
        } else {
            *hdr = (uint8_t)(c - 1);
        }
    }
    FIELD(uint32_t, sub, 0x80) = 0;
    FIELD(uint32_t, sub, 0x84) = 0;
    FIELD(uint32_t, sub, 0x88) = 0;
    FIELD(uint32_t, sub, 0) = 0x5da4b0;
    CALL_THIS(GAME_VAR(uint32_t, 0x5da4c4), sub, 0x7fffffff);
    {
        uint8_t *vec = sub + 0x5c;
        uint32_t first = FIELD(uint32_t, sub, 0x60);
        uint32_t last = FIELD(uint32_t, sub, 0x64);
        CALL_THIS(0x413950, vec, first, last);
        CALL_THIS(0x41cd70, vec);
    }
    CALL_THIS(0x549630, sub);
    FIELD(uint32_t, self, 0) = 0x5db258;
}
