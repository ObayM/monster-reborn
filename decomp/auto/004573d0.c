#include "../decomp.h"

/* destructor: releases refcounted buffer at +0xa8, tears down the subobject at +0x28
   (vtable reset, vector destroy, virtual/member calls) and calls the base destructor */
GAME_FN(0x4573d0, THISCALL, uint32_t, Obj_Dtor_4573d0, (uint8_t *self)) {
    uint32_t begin, end, e, p;

    CALL(sub_4a9db0, self + 0xb4);

    p = FIELD(uint32_t, self, 0xa8);
    if (p != 0) {
        uint8_t *rc = (uint8_t *)(p - 1);
        uint8_t c = *rc;
        if (c == 0 || c == 0xff) {
            CALL(sub_54a2d0, rc);
        } else {
            *rc = (uint8_t)(c - 1);
        }
    }
    FIELD(uint32_t, self, 0xa8) = 0;
    FIELD(uint32_t, self, 0xac) = 0;
    FIELD(uint32_t, self, 0xb0) = 0;

    FIELD(uint32_t, self, 0x28) = 0x5da4b0;
    CALL_THIS(GAME_VAR(uint32_t, 0x5da4c4), self + 0x28, 0x7fffffff);

    begin = FIELD(uint32_t, self, 0x88);
    end = FIELD(uint32_t, self, 0x8c);
    for (e = begin; e != end; e += 8) {
        CALL(Obj_ScalarDelete_40f0a0, (void *)e, 0);
    }
    FIELD(uint32_t, self, 0x8c) = begin;

    end = FIELD(uint32_t, self, 0x88);
    for (e = end; e != begin; e += 8) {
        CALL(Obj_ScalarDelete_40f0a0, (void *)e, 0);
    }

    p = FIELD(uint32_t, self, 0x88);
    CALL(sub_54a2d0, p);
    FIELD(uint32_t, self, 0x88) = 0;
    FIELD(uint32_t, self, 0x8c) = 0;
    FIELD(uint32_t, self, 0x90) = 0;

    CALL(sub_549630, self + 0x28);
    return CALL(sub_45cfe0, self);
}
