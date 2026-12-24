#include "../decomp.h"

/* Destructor-style cleanup: releases a refcounted pointer, clears fields, and tears down subobjects. */
GAME_FN(0x487680, THISCALL, uint32_t, Class_Destructor_487680, (uint8_t *self)) {
    uint32_t p = FIELD(uint32_t, self, 0xa4);
    if (p != 0) {
        uint8_t *q = (uint8_t *)(p - 1);
        uint8_t c = *q;
        if (c == 0 || c == 0xff) {
            CALL_CDECL(0x54a2d0, q);
        } else {
            *q = (uint8_t)(c - 1);
        }
    }

    FIELD(uint32_t, self, 0xa4) = 0;
    FIELD(uint32_t, self, 0xa8) = 0;
    FIELD(uint32_t, self, 0xac) = 0;
    FIELD(uint32_t, self, 0x24) = 0x5da4b0;

    CALL_THIS(GAME_VAR(uint32_t, 0x5da4c4), self + 0x24, 0x7fffffff);
    CALL_THIS(0x413950, self + 0x80, FIELD(uint32_t, self, 0x84), FIELD(uint32_t, self, 0x88));
    CALL_THIS(0x41cd70, self + 0x80);
    CALL_THIS(0x549630, self + 0x24);
    return CALL_THIS(0x45cfe0, self);
}
