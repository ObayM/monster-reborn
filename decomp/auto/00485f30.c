#include "../decomp.h"

/* destructor-like cleanup: releases a refcounted buffer, clears embedded fields and destroys sub-objects */
GAME_FN(0x485f30, THISCALL, void, sub_485f30_485f30, (uint8_t *self)) {
    uint8_t *base = self + 0x10;
    uint8_t *p = *(uint8_t **)(self + 0x90);

    if (p != NULL) {
        uint8_t c = p[-1];
        if (c == 0 || c == 0xff) {
            CALL_CDECL(0x54a2d0, p - 1);
        } else {
            p[-1] = (uint8_t)(c - 1);
        }
    }
    *(uint32_t *)(self + 0x90) = 0;
    *(uint32_t *)(self + 0x94) = 0;
    *(uint32_t *)(self + 0x98) = 0;

    *(uint32_t *)(self + 0x10) = 0x5da4b0;
    CALL_THIS(GAME_VAR(uint32_t, 0x5da4c4), base, 0x7fffffff);

    {
        uint32_t last  = *(uint32_t *)(base + 0x64);
        uint32_t first = *(uint32_t *)(base + 0x60);
        CALL_THIS(0x413950, base + 0x5c, first, last);
    }

    CALL_THIS(0x41cd70, base + 0x5c);
    CALL_THIS(0x549630, base);

    *(uint32_t *)(self + 0x0) = 0x5db258;
}
