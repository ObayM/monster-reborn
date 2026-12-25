#include "../decomp.h"

/* destructor-like teardown: releases refcounted string at +0x98, clears the vector at +0x78, then runs base cleanup */
GAME_FN(0x4151b0, THISCALL, uint32_t, sub_4151b0, (uint32_t self)) {
    uint32_t s = self + 0x18;
    uint32_t p = FIELD(uint32_t, self, 0x98);
    if (p != 0) {
        uint8_t c = FIELD(uint8_t, p - 1, 0);
        if (c == 0 || c == 0xff) {
            CALL(sub_54a2d0, p - 1);
        } else {
            FIELD(uint8_t, p - 1, 0) = (uint8_t)(c - 1);
        }
    }
    FIELD(uint32_t, s, 0x80) = 0;
    FIELD(uint32_t, s, 0x84) = 0;
    FIELD(uint32_t, s, 0x88) = 0;
    FIELD(uint32_t, s, 0) = 0x5da4b0;
    CALL_THIS(GAME_VAR(uint32_t, 0x5da4c4), s, 0x7fffffff);

    uint32_t begin = FIELD(uint32_t, s, 0x60);
    uint32_t end = FIELD(uint32_t, s, 0x64);
    uint32_t it;
    for (it = begin; it != end; it += 8) {
        CALL(RefHolder_ReleaseVirtual, it);
    }
    FIELD(uint32_t, s, 0x64) = begin;
    it = FIELD(uint32_t, s, 0x60);
    while (it != begin) {
        CALL(Obj_ScalarDelete_40f0a0, it, 0);
        it += 8;
    }
    CALL(sub_54a2d0, FIELD(uint32_t, s, 0x60));
    FIELD(uint32_t, s, 0x60) = 0;
    FIELD(uint32_t, s, 0x64) = 0;
    FIELD(uint32_t, s, 0x68) = 0;
    CALL(sub_549630, s);
    return CALL(sub_45cfe0, self);
}
