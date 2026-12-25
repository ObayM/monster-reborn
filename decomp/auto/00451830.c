#include "../decomp.h"

/* destructor-like teardown: releases refcounted string at +0x94, destroys 8-byte element vector at +0x74, then base cleanup */
GAME_FN(0x451830, THISCALL, uint32_t, sub_451830, (uint32_t this_)) {
    uint32_t esi = this_ + 0x14;
    uint32_t p = FIELD(uint32_t, this_, 0x94);
    uint32_t ebp, edi, ebx;

    if (p != 0) {
        uint8_t c = FIELD(uint8_t, p - 1, 0);
        if (c == 0 || c == 0xff) {
            CALL(sub_54a2d0, p - 1);
        } else {
            FIELD(uint8_t, p - 1, 0) = (uint8_t)(c - 1);
        }
    }
    FIELD(uint32_t, esi, 0x80) = 0;
    FIELD(uint32_t, esi, 0x84) = 0;
    FIELD(uint32_t, esi, 0x88) = 0;
    FIELD(uint32_t, esi, 0) = 0x5da4b0;
    CALL_THIS(GAME_VAR(uint32_t, 0x5da4c4), esi, 0x7fffffff);

    ebp = FIELD(uint32_t, esi, 0x60);
    ebx = FIELD(uint32_t, esi, 0x64);
    edi = ebp;
    while (edi != ebx) {
        CALL(Obj_ScalarDelete_40f0a0, edi, 0);
        edi += 8;
    }
    FIELD(uint32_t, esi, 0x64) = ebp;
    edi = FIELD(uint32_t, esi, 0x60);
    ebx = ebp;
    while (edi != ebx) {
        CALL(Obj_ScalarDelete_40f0a0, edi, 0);
        edi += 8;
    }
    CALL(sub_54a2d0, FIELD(uint32_t, esi, 0x60));
    FIELD(uint32_t, esi, 0x60) = 0;
    FIELD(uint32_t, esi, 0x64) = 0;
    FIELD(uint32_t, esi, 0x68) = 0;
    CALL(sub_549630, esi);
    return CALL(sub_45cfe0, this_);
}
