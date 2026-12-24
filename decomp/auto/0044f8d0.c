#include "../decomp.h"

/* destructor-like teardown: releases refcounted string at +0xa8, resets sub-objects, drops shared globals when the instance count hits zero, then calls base cleanup */
GAME_FN(0x44f8d0, THISCALL, uint32_t, sub_44f8d0, (uint32_t this_)) {
    uint32_t esi = this_ + 0x28;
    uint32_t edi;
    uint32_t p = FIELD(uint32_t, this_, 0xa8);

    if (p != 0) {
        uint8_t c = FIELD(uint8_t, p - 1, 0);
        if (c == 0 || c == 0xff) {
            CALL_CDECL(0x54a2d0, p - 1);
        } else {
            FIELD(uint8_t, p - 1, 0) = (uint8_t)(c - 1);
        }
    }
    FIELD(uint32_t, esi, 0x80) = 0;
    FIELD(uint32_t, esi, 0x84) = 0;
    FIELD(uint32_t, esi, 0x88) = 0;
    FIELD(uint32_t, esi, 0) = 0x5da4b0;
    CALL_THIS(GAME_VAR(uint32_t, 0x5da4c4), esi, 0x7fffffff);

    edi = esi + 0x5c;
    CALL_THIS(0x413950, edi, FIELD(uint32_t, esi, 0x60), FIELD(uint32_t, esi, 0x64));
    CALL_THIS(0x41cd70, edi);
    CALL_THIS(0x549630, esi);

    FIELD(uint32_t, this_, 0x24) = 0x5da888;
    GAME_VAR(uint32_t, 0x5f2ff0) = GAME_VAR(uint32_t, 0x5f2ff0) - 1;
    if (GAME_VAR(uint32_t, 0x5f2ff0) == 0) {
        uint32_t o = GAME_VAR(uint32_t, 0x5f2ff8);
        if (o != 0) {
            CALL_THIS(((uint32_t *)*(uint32_t *)o)[0x34 / 4], o, 1);
            GAME_VAR(uint32_t, 0x5f2ff8) = 0;
        }
        o = GAME_VAR(uint32_t, 0x5f2ff4);
        if (o != 0) {
            CALL_THIS(((uint32_t *)*(uint32_t *)o)[0x34 / 4], o, 1);
            GAME_VAR(uint32_t, 0x5f2ff4) = 0;
        }
    }
    return CALL_THIS(0x45cfe0, this_);
}
