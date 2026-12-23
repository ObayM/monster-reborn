#include "../decomp.h"

/* destructor: releases a ref-counted string, tears down embedded sub-objects and resets vtables */
GAME_FN(0x46eb80, THISCALL, void, Obj_Dtor_46eb80, (uint8_t *self)) {
    uint32_t p = FIELD(uint32_t, self, 0xe4);
    if (p != 0) {
        uint8_t c = *(uint8_t *)(p - 1);
        if (c == 0 || c == 0xff) {
            CALL_CDECL(0x54a2d0, p - 1);
        } else {
            *(uint8_t *)(p - 1) = (uint8_t)(c - 1);
        }
    }
    FIELD(uint32_t, self, 0xe4) = 0;
    FIELD(uint32_t, self, 0xe8) = 0;
    FIELD(uint32_t, self, 0xec) = 0;

    FIELD(uint32_t, self, 0x64) = 0x5da4b0;
    CALL_THIS(GAME_VAR(uint32_t, 0x5da4c4), self + 0x64, 0x7fffffff);

    {
        uint32_t end = FIELD(uint32_t, self, 0xc8);
        uint32_t begin = FIELD(uint32_t, self, 0xc4);
        CALL_THIS(0x413950, self + 0xc0, begin, end);
    }
    CALL_THIS(0x41cd70, self + 0xc0);
    CALL_THIS(0x549630, self + 0x64);

    FIELD(uint32_t, self, 0x00) = 0x5daa98;
    FIELD(uint32_t, self, 0x04) = 0x5daa58;

    {
        uint32_t q = FIELD(uint32_t, self, 0x0c);
        if (q != 0) {
            if (q == (uint32_t)(self + 4)) {
                uint32_t obj = FIELD(uint32_t, self, 0x08);
                if (obj != 0) {
                    uint32_t vt = *(uint32_t *)obj;
                    CALL_THIS(*(uint32_t *)(vt + 0x24), obj, 1);
                }
            } else {
                uint32_t prev1 = FIELD(uint32_t, self, 0x10);
                FIELD(uint32_t, (uint8_t *)q, 0x0c) = prev1;
                uint32_t prev2 = FIELD(uint32_t, self, 0x10);
                uint32_t q2 = FIELD(uint32_t, self, 0x0c);
                FIELD(uint32_t, (uint8_t *)prev2, 0x08) = q2;
            }
            FIELD(uint32_t, self, 0x10) = 0;
            FIELD(uint32_t, self, 0x0c) = 0;
        }
    }
    FIELD(uint32_t, self, 0x08) = 0;
    FIELD(uint32_t, self, 0x04) = 0x5da448;
}
