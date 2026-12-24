#include "../decomp.h"

/* tears down a large game object's subobjects and vtables */
GAME_FN(0x441ea0, THISCALL, uint32_t, Object_Cleanup_441ea0, (uint8_t *self)) {
    uint8_t *p = self + 0x178;
    uint32_t e;

    FIELD(uint32_t, p, 0) = 0x5da9f0;
    e = FIELD(uint32_t, p, 8);
    if (e != 0) {
        if (e == (uint32_t)(uintptr_t)p) {
            uint32_t obj = FIELD(uint32_t, p, 4);
            if (obj != 0) {
                uint32_t vtbl = FIELD(uint32_t, (void *)(uintptr_t)obj, 0);
                uint32_t fn = FIELD(uint32_t, (void *)(uintptr_t)vtbl, 0);
                CALL_THIS(fn, (void *)(uintptr_t)obj, 1);
            }
        } else {
            uint32_t prev = FIELD(uint32_t, p, 0xc);
            FIELD(uint32_t, (void *)(uintptr_t)e, 0xc) = prev;
            uint32_t prev2 = FIELD(uint32_t, p, 0xc);
            uint32_t next2 = FIELD(uint32_t, p, 8);
            FIELD(uint32_t, (void *)(uintptr_t)prev2, 8) = next2;
        }
        FIELD(uint32_t, p, 0xc) = 0;
        FIELD(uint32_t, p, 8) = 0;
    }
    FIELD(uint32_t, p, 4) = 0;
    FIELD(uint32_t, p, 0) = 0x5da448;
    FIELD(uint32_t, self, 0x174) = 0x5da8dc;

    uint8_t *q = self + 0xe8;
    uint32_t q80 = FIELD(uint32_t, q, 0x80);
    if (q80 != 0) {
        uint8_t *b = (uint8_t *)(uintptr_t)(q80 - 1);
        uint8_t c = *b;
        if (c == 0 || c == 0xff) {
            CALL_CDECL(0x54a2d0, b);
        } else {
            *b = (uint8_t)(c - 1);
        }
    }
    FIELD(uint32_t, q, 0x80) = 0;
    FIELD(uint32_t, q, 0x84) = 0;
    FIELD(uint32_t, q, 0x88) = 0;
    FIELD(uint32_t, q, 0) = 0x5da4b0;
    CALL_THIS(GAME_VAR(uint32_t, 0x5da4c4), q, 0x7fffffff);

    uint8_t *r = q + 0x5c;
    CALL_THIS(0x41cdc0, r);
    CALL_THIS(0x41cd70, r);
    CALL_THIS(0x549630, q);

    uint8_t *s = self + 0x5c;
    CALL_THIS(0x402850, s + 0x7c, 1);
    FIELD(uint32_t, s, 0) = 0x5da4b0;
    CALL_THIS(0x40ee40, s);
    CALL_THIS(0x41cd70, s + 0x5c);
    CALL_THIS(0x549630, s);

    uint8_t *t = self + 0x48;
    FIELD(uint32_t, t + 4, 0) = 0x5da9f0;
    CALL_THIS(0x443050, t + 4);
    FIELD(uint32_t, t + 4, 0) = 0x5da448;
    FIELD(uint32_t, t, 0) = 0x5da8dc;
    CALL_THIS(0x402850, self + 0x34, 1);

    FIELD(uint32_t, self, 0) = 0x5dac44;
    return CALL_THIS(0x45cfe0, self);
}
