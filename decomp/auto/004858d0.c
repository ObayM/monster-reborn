#include "../decomp.h"

/* initializes the object's members and vtables after releasing any previous refcounted buffer */
GAME_FN(0x4858d0, THISCALL, uint32_t, Class_Init_4858d0, (uint8_t *self))
{
    uint32_t p = FIELD(uint32_t, self, 0x224);
    if (p != 0) {
        uint8_t *ref = (uint8_t *)(p - 1);
        uint8_t c = *ref;
        if (c == 0 || c == 0xff) {
            CALL_CDECL(0x54a2d0, ref);
        } else {
            *ref = (uint8_t)(c - 1);
        }
    }
    FIELD(uint32_t, self, 0x224) = 0;
    FIELD(uint32_t, self, 0x228) = 0;
    FIELD(uint32_t, self, 0x22c) = 0;

    uint8_t *a = self + 0x16c;
    uint8_t *b = self + 0x194;
    CALL_THIS(0x402850, b + 0x7c, 1);
    FIELD(uint32_t, b, 0x00) = 0x5da4b0;
    CALL_THIS(GAME_VAR(uint32_t, 0x5da4c4), b, 0x7fffffff);
    CALL_THIS(0x41cdc0, b + 0x5c);
    CALL_THIS(0x41cd70, b + 0x5c);
    CALL_THIS(0x549630, b);
    CALL_THIS(0x45cfe0, a);

    uint8_t *c = self + 0xa8;
    uint8_t *d = self + 0x14c;
    uint8_t *e = self + 0x150;
    FIELD(uint32_t, e, 0x00) = 0x5da9f0;
    CALL_THIS(0x443050, e);
    FIELD(uint32_t, e, 0x00) = 0x5da448;
    FIELD(uint32_t, d, 0x00) = 0x5da8dc;

    uint8_t *f = self + 0xc0;
    CALL_THIS(0x402850, f + 0x7c, 1);
    CALL_THIS(0x40eb30, f);
    CALL_THIS(0x45cfe0, c);

    uint8_t *g = self + 0x1c;
    CALL_THIS(0x402850, g + 0x7c, 1);
    FIELD(uint32_t, g, 0x00) = 0x5da4b0;
    CALL_THIS(GAME_VAR(uint32_t, 0x5da4c4), g, 0x7fffffff);
    CALL_THIS(0x41cdc0, g + 0x5c);
    CALL_THIS(0x41cd70, g + 0x5c);
    uint32_t result = CALL_THIS(0x549630, g);

    FIELD(uint32_t, self, 0x00) = 0x5db258;
    return result;
}
