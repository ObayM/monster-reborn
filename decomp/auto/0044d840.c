#include "../decomp.h"

/* destructor-like teardown: releases refcounted string at +0x90, destroys the 8-byte element vector at +0x70, then base cleanup */
GAME_FN(0x44d840, THISCALL, uint32_t, sub_44d840_44d840, (uint32_t self)) {
    uint32_t base = self + 0x10;
    uint32_t str = FIELD(uint32_t, self, 0x90);
    uint32_t ebp, ebx, edi;

    if (str != 0) {
        uint8_t c = FIELD(uint8_t, str - 1, 0);
        if (c == 0 || c == 0xff) {
            CALL_CDECL(0x54a2d0, str - 1);
        } else {
            FIELD(uint8_t, str - 1, 0) = (uint8_t)(c - 1);
        }
    }
    FIELD(uint32_t, self, 0x90) = 0;
    FIELD(uint32_t, self, 0x94) = 0;
    FIELD(uint32_t, self, 0x98) = 0;
    FIELD(uint32_t, base, 0) = 0x5da4b0;
    CALL_THIS(GAME_VAR(uint32_t, 0x5da4c4), base, 0x7fffffff);

    ebp = FIELD(uint32_t, base, 0x60);
    ebx = FIELD(uint32_t, base, 0x64);
    edi = ebp;
    while (edi != ebx) {
        CALL_THIS(0x40f0a0, edi, 0);
        edi += 8;
    }
    FIELD(uint32_t, base, 0x64) = ebp;
    edi = FIELD(uint32_t, base, 0x60);
    ebx = ebp;
    while (edi != ebx) {
        CALL_THIS(0x40f0a0, edi, 0);
        edi += 8;
    }
    CALL_CDECL(0x54a2d0, FIELD(uint32_t, base, 0x60));
    FIELD(uint32_t, base, 0x60) = 0;
    FIELD(uint32_t, base, 0x64) = 0;
    FIELD(uint32_t, base, 0x68) = 0;
    CALL_THIS(0x549630, base);
    return CALL_THIS(0x45cfe0, self);
}
