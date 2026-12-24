#include "../decomp.h"

/* releases a shared buffer, resets an embedded member's vtable and clears its vector, then calls base cleanup */
GAME_FN(0x458350, THISCALL, uint32_t, Obj_Destruct_458350, (uint8_t *self)) {
    uint32_t begin, end, i, p;

    CALL_THIS(0x4a9db0, (uint32_t *)(self + 0xb0));

    p = *(uint32_t *)(self + 0xa4);
    if (p != 0) {
        uint8_t c = *(uint8_t *)(p - 1);
        if (c == 0 || c == 0xff) {
            CALL_CDECL(0x54a2d0, p - 1);
        } else {
            *(uint8_t *)(p - 1) = (uint8_t)(c - 1);
        }
    }
    *(uint32_t *)(self + 0xa4) = 0;
    *(uint32_t *)(self + 0xa8) = 0;
    *(uint32_t *)(self + 0xac) = 0;

    *(uint32_t *)(self + 0x24) = 0x5da4b0;
    CALL_THIS(GAME_VAR(uint32_t, 0x5da4c4), (uint32_t *)(self + 0x24), 0x7fffffff);

    begin = *(uint32_t *)(self + 0x84);
    end = *(uint32_t *)(self + 0x88);
    for (i = begin; i != end; i += 8) {
        CALL_THIS(0x40f0a0, (uint8_t *)i, 0);
    }
    *(uint32_t *)(self + 0x88) = begin;

    for (i = *(uint32_t *)(self + 0x84); i != begin; i += 8) {
        CALL_THIS(0x40f0a0, (uint8_t *)i, 0);
    }

    begin = *(uint32_t *)(self + 0x84);
    CALL_CDECL(0x54a2d0, begin);
    *(uint32_t *)(self + 0x84) = 0;
    *(uint32_t *)(self + 0x88) = 0;
    *(uint32_t *)(self + 0x8c) = 0;

    CALL_THIS(0x549630, self + 0x24);
    return CALL_THIS(0x45cfe0, (uint32_t *)self);
}
