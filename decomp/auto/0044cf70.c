#include "../decomp.h"

/* Teardown routine: releases a refcounted buffer, resets embedded containers, tears down sub-objects. */
GAME_FN(0x44cf70, THISCALL, uint32_t, GameObj_Teardown_44cf70, (uint32_t this_ptr)) {
    uint8_t *self = (uint8_t *)this_ptr;

    CALL_THIS(0x4a9db0, (uint32_t)(self + 0x964));

    uint32_t ref = *(uint32_t *)(self + 0x958);
    if (ref != 0) {
        uint8_t *p = (uint8_t *)(ref - 1);
        uint8_t c = *p;
        if (c == 0 || c == 0xff) {
            CALL_CDECL(0x54a2d0, (uint32_t)p);
        } else {
            *p = (uint8_t)(c - 1);
        }
    }

    *(uint32_t *)(self + 0x958) = 0;
    *(uint32_t *)(self + 0x95c) = 0;
    *(uint32_t *)(self + 0x960) = 0;

    *(uint32_t *)(self + 0x8d8) = 0x5da4b0;
    CALL_THIS(GAME_VAR(uint32_t, 0x5da4c4), (uint32_t)(self + 0x8d8), 0x7fffffff);

    uint32_t ebx = *(uint32_t *)(self + 0x938);
    uint32_t end = *(uint32_t *)(self + 0x93c);
    CALL_THIS(0x413a00, (uint32_t)(self + 0x934), ebx, end);
    *(uint32_t *)(self + 0x93c) = ebx;

    uint32_t ebp = *(uint32_t *)(self + 0x938);
    while (ebp != ebx) {
        CALL_THIS(0x40f0a0, ebp, 0);
        ebp += 8;
    }

    uint32_t begin = *(uint32_t *)(self + 0x938);
    CALL_CDECL(0x54a2d0, begin);
    *(uint32_t *)(self + 0x938) = 0;
    *(uint32_t *)(self + 0x93c) = 0;
    *(uint32_t *)(self + 0x940) = 0;

    CALL_THIS(0x549630, (uint32_t)(self + 0x8d8));
    CALL_THIS(0x45cfe0, (uint32_t)(self + 0x8c0));

    return CALL_STD(0x5c3c2d, (uint32_t)self, 0x460, 2, 0x44c9a0);
}
