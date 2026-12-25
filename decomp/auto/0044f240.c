#include "../decomp.h"

/* destructor: releases refcounted string at +0xa0, resets vtable at +0x20, destroys the 8-byte element vector at +0x80, then base-destructs */
GAME_FN(0x44f240, THISCALL, uint32_t, sub_44f240, (uint32_t self)) {
    uint32_t base = self + 0x20;
    uint32_t str, start, end, p;
    uint8_t c;

    CALL(Obj_Destroy_41eed0, self + 0xac);

    str = FIELD(uint32_t, self, 0xa0);
    if (str != 0) {
        c = FIELD(uint8_t, str - 1, 0);
        if (c == 0 || c == 0xff) {
            CALL(sub_54a2d0, str - 1);
        } else {
            FIELD(uint8_t, str - 1, 0) = (uint8_t)(c - 1);
        }
    }
    FIELD(uint32_t, self, 0xa0) = 0;
    FIELD(uint32_t, self, 0xa4) = 0;
    FIELD(uint32_t, self, 0xa8) = 0;
    FIELD(uint32_t, self, 0x20) = 0x5da4b0;

    CALL_THIS(GAME_VAR(uint32_t, 0x5da4c4), base, 0x7fffffff);

    start = FIELD(uint32_t, base, 0x60);
    end = FIELD(uint32_t, base, 0x64);
    for (p = start; p != end; p += 8) {
        CALL(Obj_ScalarDelete_40f0a0, p, 0);
    }
    FIELD(uint32_t, base, 0x64) = start;

    p = FIELD(uint32_t, base, 0x60);
    while (p != start) {
        CALL(Obj_ScalarDelete_40f0a0, p, 0);
        p += 8;
    }
    CALL(sub_54a2d0, FIELD(uint32_t, base, 0x60));
    FIELD(uint32_t, base, 0x60) = 0;
    FIELD(uint32_t, base, 0x64) = 0;
    FIELD(uint32_t, base, 0x68) = 0;

    CALL(sub_549630, base);
    return CALL(sub_45cfe0, self);
}
