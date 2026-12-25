#include "../decomp.h"

/* destructor: releases a refcounted buffer, tears down a nested container and this object's sub-objects */
GAME_FN(0x413f50, THISCALL, uint32_t, Obj_Dtor_413f50, (uint8_t *self)) {
    uint32_t v;
    uint32_t p;
    uint32_t begin, end;

    *(uint32_t *)(self + 0xc4) = 0x5da720;

    v = GAME_VAR(uint32_t, 0x5f33e8) - 1;
    GAME_VAR(uint32_t, 0x5f33e8) = v;
    if (v == 0) {
        p = GAME_VAR(uint32_t, 0x5f33ec);
        if (p != 0) {
            uint32_t vt = *(uint32_t *)p;
            CALL_THIS(*(uint32_t *)(vt + 0x34), (void *)p, 1);
            GAME_VAR(uint32_t, 0x5f33ec) = 0;
        }
    }

    p = *(uint32_t *)(self + 0xb8);
    if (p != 0) {
        uint8_t c = *(uint8_t *)(p - 1);
        if (c == 0 || c == 0xff) {
            CALL(sub_54a2d0, p - 1);
        } else {
            *(uint8_t *)(p - 1) = (uint8_t)(c - 1);
        }
    }
    *(uint32_t *)(self + 0xb8) = 0;
    *(uint32_t *)(self + 0xbc) = 0;
    *(uint32_t *)(self + 0xc0) = 0;

    *(uint32_t *)(self + 0x38) = 0x5da4b0;
    CALL_THIS(GAME_VAR(uint32_t, 0x5da4c4), self + 0x38, 0x7fffffff);

    begin = *(uint32_t *)(self + 0x98);
    end = *(uint32_t *)(self + 0x9c);

    CALL(Range_DestroyObjects, begin, end);
    *(uint32_t *)(self + 0x9c) = begin;

    p = *(uint32_t *)(self + 0x98);
    while (p != begin) {
        CALL(Obj_ScalarDelete_40f0a0, (uint8_t *)p, 0);
        p += 8;
    }

    CALL(sub_54a2d0, *(uint32_t *)(self + 0x98));
    *(uint32_t *)(self + 0x98) = 0;
    *(uint32_t *)(self + 0x9c) = 0;
    *(uint32_t *)(self + 0xa0) = 0;

    CALL(sub_549630, self + 0x38);
    return CALL(sub_45cfe0, self);
}
