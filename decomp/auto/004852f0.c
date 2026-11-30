#include "../decomp.h"

/* destructor: destroys the member array at +0x104, releases the refcounted buffer at +0x90, then runs the base-class destructors */
GAME_FN(0x4852f0, THISCALL, uint32_t, sub_4852f0_4852f0, (uint8_t *self)) {
    uint8_t *base = self + 0x10;
    uint8_t *p;
    uint32_t r;
    CALL_STD(0x5c3c2d, (uint32_t)(self + 0x104), 0xdc, 2, 0x41aad0);
    p = FIELD(uint8_t *, self, 0x90);
    if (p != NULL) {
        uint8_t c = p[-1];
        if (c == 0 || c == 0xff) {
            CALL_CDECL(0x54a2d0, (uint32_t)(p - 1));
        } else {
            p[-1] = (uint8_t)(c - 1);
        }
    }
    FIELD(uint32_t, base, 0x80) = 0;
    FIELD(uint32_t, base, 0x84) = 0;
    FIELD(uint32_t, base, 0x88) = 0;
    FIELD(uint32_t, base, 0) = 0x5da4b0;
    CALL_THIS(GAME_VAR(uint32_t, 0x5da4c4), base, 0x7fffffff);
    {
        uint32_t first = FIELD(uint32_t, base, 0x60);
        uint32_t last = FIELD(uint32_t, base, 0x64);
        CALL_THIS(0x413950, base + 0x5c, first, last);
    }
    CALL_THIS(0x41cd70, base + 0x5c);
    r = CALL_THIS(0x549630, base);
    FIELD(uint32_t, self, 0) = 0x5db258;
    return r;
}
