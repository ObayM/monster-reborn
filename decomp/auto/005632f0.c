#include "../decomp.h"

/* destructor-like routine: releases three shared-ref members, frees buffers, destroys vectors */
GAME_FN(0x5632f0, THISCALL, uint32_t, sub_5632f0, (uint8_t *self)) {
    uint8_t *p;
    uint32_t next, prev, obj, vt;

    FIELD(uint32_t, self, 0x0) = 0x5dcdb4;

    p = self + 0x3b4;
    FIELD(uint32_t, p, 0x0) = 0x5db470;
    next = FIELD(uint32_t, p, 0x8);
    if (next != 0) {
        if (next == (uint32_t)(uintptr_t)p) {
            obj = FIELD(uint32_t, p, 0x4);
            if (obj != 0) {
                vt = *(uint32_t *)(uintptr_t)obj;
                CALL_THIS(*(uint32_t *)(uintptr_t)(vt + 4), (uint8_t *)(uintptr_t)obj, 1);
            }
        } else {
            prev = FIELD(uint32_t, p, 0xc);
            FIELD(uint32_t, (uint8_t *)(uintptr_t)next, 0xc) = prev;
            prev = FIELD(uint32_t, p, 0xc);
            next = FIELD(uint32_t, p, 0x8);
            FIELD(uint32_t, (uint8_t *)(uintptr_t)prev, 0x8) = next;
        }
        FIELD(uint32_t, p, 0xc) = 0;
        FIELD(uint32_t, p, 0x8) = 0;
    }
    FIELD(uint32_t, p, 0x4) = 0;
    FIELD(uint32_t, p, 0x0) = 0x5da448;

    p = self + 0x3a0;
    FIELD(uint32_t, p, 0x0) = 0x5db478;
    next = FIELD(uint32_t, p, 0x8);
    if (next != 0) {
        if (next == (uint32_t)(uintptr_t)p) {
            obj = FIELD(uint32_t, p, 0x4);
            if (obj != 0) {
                CALL(StringArray_Destroy, (uint8_t *)(uintptr_t)obj, 1);
            }
        } else {
            prev = FIELD(uint32_t, p, 0xc);
            FIELD(uint32_t, (uint8_t *)(uintptr_t)next, 0xc) = prev;
            prev = FIELD(uint32_t, p, 0xc);
            next = FIELD(uint32_t, p, 0x8);
            FIELD(uint32_t, (uint8_t *)(uintptr_t)prev, 0x8) = next;
        }
        FIELD(uint32_t, p, 0xc) = 0;
        FIELD(uint32_t, p, 0x8) = 0;
    }
    FIELD(uint32_t, p, 0x4) = 0;
    FIELD(uint32_t, p, 0x0) = 0x5da448;

    p = self + 0x38c;
    FIELD(uint32_t, p, 0x0) = 0x5db480;
    CALL(SharedRef_Release, p);
    FIELD(uint32_t, p, 0x0) = 0x5da448;

    CALL(RefString_Release, self + 0x364, 1);

    {
        uint32_t v = FIELD(uint32_t, self, 0x358);
        CALL(sub_54a2d0, v);
        FIELD(uint32_t, self, 0x358) = 0;
        FIELD(uint32_t, self, 0x35c) = 0;
        FIELD(uint32_t, self, 0x360) = 0;
    }
    {
        uint32_t v = FIELD(uint32_t, self, 0x200);
        CALL(sub_54a2d0, v);
        FIELD(uint32_t, self, 0x200) = 0;
        FIELD(uint32_t, self, 0x204) = 0;
        FIELD(uint32_t, self, 0x208) = 0;
    }

    CALL(VectorDtorIterator_5c3c2d, (uint32_t)(uintptr_t)(self + 0xfc), 0x10, 0x10, AT_Buffer_Free_45b9f0);

    {
        uint8_t *it = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0xf0);
        uint8_t *end = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0xf4);
        while (it != end) {
            CALL(sub_494810, it);
            it += 8;
        }
        {
            uint32_t v = FIELD(uint32_t, self, 0xf0);
            CALL(sub_54a2d0, v);
            FIELD(uint32_t, self, 0xf0) = 0;
            FIELD(uint32_t, self, 0xf4) = 0;
            FIELD(uint32_t, self, 0xf8) = 0;
        }
    }

    CALL(sub_563090, self + 0x7c);
    return CALL(sub_563090, self + 0xc);
}
